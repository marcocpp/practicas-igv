#include <fstream>
#include <string>

#include "igvEscena3D.h"
#include "igvCaracola.h"

namespace
{
    // Suelo: cuadrado de 14 x 14 centrado en el origen
    const float INI_SUELO = -7.0f;
    const float TAM_SUELO = 14.0f;
    const int DIV_SUELO = 70; ///< 70 x 70 quads (5041 vértices): se ven el brillo y el círculo del foco
    const float REP_TEXTURA = 4.0f; ///< Veces que se repite la textura en cada eje del suelo

    /**
     * Busca una imagen de la carpeta texturas. La ruta es relativa al
     * directorio de ejecución, que depende del IDE (la carpeta del proyecto,
     * cmake-build-debug, build/Release...): se prueba subiendo niveles
     */
    std::string ruta_textura(const std::string& nombre)
    {
        std::string ruta = "texturas/" + nombre;
        for (int i = 0; i < 4; i++)
        {
            if (std::ifstream(ruta).good())
            {
                return ruta;
            }
            ruta = "../" + ruta;
        }
        return "texturas/" + nombre; // no está: igvTextura avisa por consola
    }
}

/**
 * Constructor: crea la malla de la caracola
 * (R0 = 0.55, r0 = 0.42, H0 = 1.1, crece x1.8 por vuelta, 3 vueltas,
 *  24 divisiones en la sección y 40 por vuelta: 2904 vértices, 5760 triángulos),
 * los materiales y las luces
 */
igvEscena3D::igvEscena3D()
    // Luz puntual, encima de los modelos y hacia la cámara: ilumina el frente
    // de la grúa y la caracola. Atenuación suave con la distancia
    : puntual(GL_LIGHT0, igvPunto3D(2.0, 5.0, 3.5)
              , igvColor(0, 0, 0), igvColor(0.95, 0.9, 0.8), igvColor(1, 1, 1)
              , 1, 0.05, 0.01)
      // Foco cerca del suelo, apuntando hacia abajo a una zona libre
      , foco(GL_LIGHT1, igvPunto3D(2.5, 2.8, -3.0)
             , igvColor(0, 0, 0), igvColor(1, 1, 0.92), igvColor(1, 1, 1)
             , 1, 0, 0
             , igvPunto3D(0, -1, 0), 30, 6)
      // Direccional tenue y azulada desde el lado contrario: rellena las sombras
      , direccional(GL_LIGHT2, igvPunto3D(-1, 1.5, -1)
                    , igvColor(0, 0, 0), igvColor(0.3, 0.32, 0.45), igvColor(0, 0, 0))
{
    malla = new igvCaracola(0.55f, 0.42f, 1.1f, 1.8f, 3, 24, 40);

    // Caracola: color crema con un brillo suave
    matMalla.set(igvColor(0.33, 0.27, 0.2), igvColor(0.93, 0.76, 0.58), igvColor(0.35, 0.35, 0.35), 30);

    // Materiales del suelo (Ka, Kd, Ks, Ns)
    materiales[0].set(igvColor(0.15, 0, 0), igvColor(0.5, 0, 0), igvColor(0.5, 0, 0), 120); // plástico rojo
    materiales[1].set(igvColor(0.33, 0.22, 0.03), igvColor(0.78, 0.57, 0.11)
                      , igvColor(0.99, 0.94, 0.81), 28); // latón
    materiales[2].set(igvColor(0, 0.05, 0), igvColor(0.4, 0.5, 0.4), igvColor(0.04, 0.7, 0.04), 10); // goma verde
    materiales[3].set(igvColor(0.2, 0.2, 0.2), igvColor(0.8, 0.8, 0.8), igvColor(0, 0, 0), 0); // blanco mate
}

/**
 * Destructor: libera la malla (el destructor de igvMallaTriangulos es virtual)
 * y las texturas
 */
igvEscena3D::~igvEscena3D()
{
    delete malla;
    malla = nullptr;
    for (igvTextura*& t : texturas)
    {
        delete t;
        t = nullptr;
    }
}

/**
 * Crea las texturas del suelo. Se llama una sola vez, desde visualizar(),
 * porque hace falta que exista el contexto de OpenGL. Después solo se
 * cambia de una a otra con glBindTexture
 */
void igvEscena3D::crear_texturas()
{
    texturas[0] = new igvTextura(8); // tablero de ajedrez de 8 x 8 generado por código
    texturas[1] = new igvTextura(ruta_textura("madera.png"));
    texturas[2] = new igvTextura(ruta_textura("baldosas.png"));
    texturas[3] = new igvTextura(ruta_textura("marmol.png"));
}

/**
 * Pinta los ejes coordenados (sin iluminación, con su color exacto)
 */
void igvEscena3D::pintar_ejes()
{
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
    glColor3f(1, 0, 0);
    glVertex3f(1000, 0, 0);
    glVertex3f(-1000, 0, 0);
    glColor3f(0, 1, 0);
    glVertex3f(0, 1000, 0);
    glVertex3f(0, -1000, 0);
    glColor3f(0, 0, 1);
    glVertex3f(0, 0, 1000);
    glVertex3f(0, 0, -1000);
    glEnd();
    glEnable(GL_LIGHTING);
}

/**
 * Pinta el suelo como una malla de div_x x div_z quads en y = 0, con normal
 * (0, 1, 0) y coordenadas de textura. OpenGL ilumina por vértice e interpola,
 * así que hacen falta muchos vértices para ver el brillo especular y el
 * círculo del foco. La textura se repite REP_TEXTURA veces en cada eje
 * (GL_REPEAT).
 */
void igvEscena3D::pintar_quad(int div_x, int div_z)
{
    float longX = TAM_SUELO / div_x; // lado de cada quad
    float longZ = TAM_SUELO / div_z;
    float rep = REP_TEXTURA / TAM_SUELO; // de coordenada del mundo a (s, t)

    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    for (int i = 0; i < div_x; i++)
    {
        for (int j = 0; j < div_z; j++)
        {
            float x0 = INI_SUELO + i * longX, x1 = x0 + longX;
            float z0 = INI_SUELO + j * longZ, z1 = z0 + longZ;
            float s0 = (x0 - INI_SUELO) * rep, s1 = (x1 - INI_SUELO) * rep;
            float t0 = (z0 - INI_SUELO) * rep, t1 = (z1 - INI_SUELO) * rep;

            // antihorario visto desde arriba: la cara delantera mira hacia +Y
            glTexCoord2f(s0, t0);
            glVertex3f(x0, -0.001f, z0);
            glTexCoord2f(s0, t1);
            glVertex3f(x0, -0.001f, z1);
            glTexCoord2f(s1, t1);
            glVertex3f(x1, -0.001f, z1);
            glTexCoord2f(s1, t0);
            glVertex3f(x1, -0.001f, z0);
        }
    }
    glEnd();
}

/**
 * Pinta el suelo con el material, la textura y los filtros elegidos.
 * En la pasada de selección se pinta de negro, el color de "ninguna parte",
 * y sin textura.
 */
void igvEscena3D::pintar_suelo(bool seleccion)
{
    if (seleccion)
    {
        glColor3ub(0, 0, 0);
        pintar_quad(DIV_SUELO, DIV_SUELO);
        return;
    }

    materiales[mat_suelo].aplicar();

    if (tex_suelo != SIN_TEXTURA)
    {
        glEnable(GL_TEXTURE_2D);
        texturas[tex_suelo]->aplicar();
        // los filtros son de cada textura: se fijan tras el bind para que la
        // elegida use siempre los del menú
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filtro_mag);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filtro_min);
    }

    pintar_quad(DIV_SUELO, DIV_SUELO);

    glDisable(GL_TEXTURE_2D); // los modelos van sin textura
}

/**
 * Marca dónde está una luz: una esfera pequeña con emisión, que se ve igual
 * con o sin luces. Si la luz está apagada la esfera es gris oscura.
 * El siguiente igvMaterial::aplicar() vuelve a poner la emisión a 0.
 */
void igvEscena3D::pintar_marca_luz(const igvFuenteLuz& luz, float r, float g, float b)
{
    GLfloat negro[] = {0, 0, 0, 1};
    GLfloat emision[] = {r, g, b, 1};
    GLfloat apagada[] = {0.15f, 0.15f, 0.15f, 1};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, negro);
    glMaterialfv(GL_FRONT, GL_SPECULAR, negro);
    glMaterialfv(GL_FRONT, GL_EMISSION, luz.esta_encendida() ? emision : apagada);

    const igvPunto3D& p = luz.getPosicion();
    glPushMatrix();
    glTranslatef(p[X], p[Y], p[Z]);
    glutSolidSphere(0.12, 12, 12);
    glPopMatrix();
}

/**
 * Aplica las luces. Se llama después de fijar la cámara y fuera de las
 * transformaciones de los modelos: así las luces quedan fijas en el mundo
 */
void igvEscena3D::aplicar_luces()
{
    GLfloat amb[] = {0.25f, 0.25f, 0.25f, 1};
    GLfloat nada[] = {0, 0, 0, 1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente ? amb : nada);

    puntual.aplicar();
    foco.aplicar();
    direccional.aplicar();
}

/**
 * Método con las llamadas OpenGL para visualizar la escena
 * @param seleccion true en la pasada de selección: no se pintan los ejes ni
 *        las marcas de las luces, la malla y el suelo se pintan de negro
 *        (tapan lo que tienen detrás, pero no se seleccionan) y la grúa con
 *        sus colores de identificador
 */
void igvEscena3D::visualizar(bool seleccion)
{
    if (texturas[0] == nullptr) // la primera vez
    {
        crear_texturas();
    }

    aplicar_luces();

    glPushMatrix();

    if (ejes && !seleccion)
    {
        pintar_ejes();
    }

    pintar_suelo(seleccion);

    // la malla: T * S * R de la P1 y, si hay animación, su giro
    glPushMatrix();
    aplicar_transformaciones(MODELO_MALLA);
    glRotatef(giroMalla, 0, 1, 0);
    if (seleccion)
    {
        glColor3ub(0, 0, 0);
    }
    else
    {
        matMalla.aplicar();
    }
    malla->visualizar();
    glPopMatrix();

    // la grúa: T * S * R de la P1; sus grados de libertad van dentro
    glPushMatrix();
    aplicar_transformaciones(MODELO_GRUA);
    grua.visualizar(seleccion);
    glPopMatrix();

    if (!seleccion)
    {
        pintar_marca_luz(puntual, 1, 0.95f, 0.5f);
        pintar_marca_luz(foco, 1, 0.6f, 0.1f);
    }

    glPopMatrix();
}

/**
 * Animación automática: la grúa mueve todos sus grados de libertad y la
 * caracola gira despacio sobre sí misma
 * @param dt Segundos desde el paso anterior
 */
void igvEscena3D::animar(float dt)
{
    grua.animar(dt);
    giroMalla += 25.0f * dt; // 25 grados por segundo
    if (giroMalla >= 360) giroMalla -= 360;
}

/**
 * Método para consultar si hay que dibujar los ejes o no
 */
bool igvEscena3D::get_ejes()
{
    return ejes;
}

/**
 * Método para activar o desactivar el dibujado de los ejes
 */
void igvEscena3D::set_ejes(bool _ejes)
{
    ejes = _ejes;
}

/**
 * Elige el modelo al que se aplican las transformaciones (0 malla, 1 grúa)
 */
void igvEscena3D::seleccionar(int i)
{
    if (i >= 0 && i < NUM_MODELOS)
    {
        modeloSel = i;
    }
}

// La traslación y la rotación se suman
void igvEscena3D::trasladar(double dx, double dy, double dz)
{
    tx[modeloSel] += dx;
    ty[modeloSel] += dy;
    tz[modeloSel] += dz;
}

void igvEscena3D::rotar(double ax, double ay, double az)
{
    rx[modeloSel] += ax;
    ry[modeloSel] += ay;
    rz[modeloSel] += az;
}

// La escala se multiplica
void igvEscena3D::escalar(double factor)
{
    esc[modeloSel] *= factor;
}

/**
 * Aplica las transformaciones del modelo i en el orden M = T * S * R:
 * el modelo se gira primero, luego se escala y por último se traslada
 */
void igvEscena3D::aplicar_transformaciones(int i)
{
    glTranslatef(tx[i], ty[i], tz[i]); // T: se aplica la última
    glScalef(esc[i], esc[i], esc[i]); // S
    glRotatef(rx[i], 1, 0, 0); // R: se aplica la primera
    glRotatef(ry[i], 0, 1, 0);
    glRotatef(rz[i], 0, 0, 1);
}

/**
 * Elige el material del suelo (0..NUM_MATERIALES-1)
 */
void igvEscena3D::setMaterialSuelo(int i)
{
    if (i >= 0 && i < NUM_MATERIALES)
    {
        mat_suelo = i;
    }
}

/**
 * Elige la textura del suelo (0..NUM_TEXTURAS-1) o SIN_TEXTURA
 */
void igvEscena3D::setTexturaSuelo(int i)
{
    if (i >= SIN_TEXTURA && i < NUM_TEXTURAS)
    {
        tex_suelo = i;
    }
}

/**
 * Filtros de la textura del suelo: GL_NEAREST o GL_LINEAR cada uno
 * @param mag Filtro de magnificación (textura vista de cerca)
 * @param min Filtro de minificación (textura vista de lejos)
 */
void igvEscena3D::setFiltros(GLint mag, GLint min)
{
    filtro_mag = mag;
    filtro_min = min;
}

/**
 * Enciende la luz si está apagada y la apaga si está encendida
 */
void igvEscena3D::alternarLuz(LuzEscena luz)
{
    igvFuenteLuz* l = nullptr;
    switch (luz)
    {
    case LUZ_AMBIENTE: ambiente = !ambiente; return;
    case LUZ_PUNTUAL: l = &puntual; break;
    case LUZ_DIRECCIONAL: l = &direccional; break;
    case LUZ_FOCO: l = &foco; break;
    }
    if (l->esta_encendida())
    {
        l->apagar();
    }
    else
    {
        l->encender();
    }
}

bool igvEscena3D::luzEncendida(LuzEscena luz) const
{
    switch (luz)
    {
    case LUZ_AMBIENTE: return ambiente;
    case LUZ_PUNTUAL: return puntual.esta_encendida();
    case LUZ_DIRECCIONAL: return direccional.esta_encendida();
    case LUZ_FOCO: return foco.esta_encendida();
    }
    return false;
}
