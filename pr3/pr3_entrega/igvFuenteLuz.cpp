#include "igvFuenteLuz.h"

/**
 * Constructor de una luz puntual (emite en todas las direcciones)
 * @param _idLuz Identificador de OpenGL (GL_LIGHT0 .. GL_LIGHT7)
 * @param _posicion Posición de la luz en el mundo
 * @param cAmb, cDif, cEsp Colores ambiental, difuso y especular
 * @param a0, a1, a2 Coeficientes de atenuación constante, lineal y cuadrática
 */
igvFuenteLuz::igvFuenteLuz(GLenum _idLuz, const igvPunto3D& _posicion
                           , const igvColor& cAmb, const igvColor& cDif, const igvColor& cEsp
                           , double a0, double a1, double a2)
    : idLuz(_idLuz), posicion(_posicion)
      , colorAmbiente(cAmb), colorDifuso(cDif), colorEspecular(cEsp)
      , aten_a0(a0), aten_a1(a1), aten_a2(a2)
{
}

/**
 * Constructor de un foco
 * @param dir_foco Dirección del eje del cono
 * @param ang_foco Semiángulo del cono, en grados (0..90)
 * @param exp_foco Exponente del foco (0..128): cuanto mayor, más se concentra
 *        la luz en el eje
 */
igvFuenteLuz::igvFuenteLuz(GLenum _idLuz, const igvPunto3D& _posicion
                           , const igvColor& cAmb, const igvColor& cDif, const igvColor& cEsp
                           , double a0, double a1, double a2
                           , const igvPunto3D& dir_foco, double ang_foco, double exp_foco)
    : igvFuenteLuz(_idLuz, _posicion, cAmb, cDif, cEsp, a0, a1, a2)
{
    direccion_foco = dir_foco;
    angulo_foco = ang_foco;
    exponente_foco = exp_foco;
}

/**
 * Constructor de una luz direccional (en el infinito, sin atenuación)
 * @param _direccion Dirección desde la escena hacia la luz
 */
igvFuenteLuz::igvFuenteLuz(GLenum _idLuz, const igvPunto3D& _direccion
                           , const igvColor& cAmb, const igvColor& cDif, const igvColor& cEsp)
    : igvFuenteLuz(_idLuz, _direccion, cAmb, cDif, cEsp, 1, 0, 0)
{
    direccional = true;
}

/**
 * Define la luz en OpenGL con todos sus parámetros si está encendida, o la
 * desactiva si está apagada. La posición se multiplica por la matriz de
 * modelado-vista actual: si se llama tras fijar la cámara y fuera de las
 * transformaciones de los modelos, la luz queda fija en el mundo.
 */
void igvFuenteLuz::aplicar() const
{
    if (!encendida)
    {
        glDisable(idLuz);
        return;
    }

    glEnable(idLuz);

    // w = 0: luz direccional; w = 1: luz posicional (puntual o foco)
    GLfloat pos[4] = {(GLfloat) posicion[X], (GLfloat) posicion[Y], (GLfloat) posicion[Z]
                      , direccional ? 0.0f : 1.0f};
    glLightfv(idLuz, GL_POSITION, pos);

    GLfloat c[4];
    colorAmbiente.cloneToFloatArray(c);
    glLightfv(idLuz, GL_AMBIENT, c);
    colorDifuso.cloneToFloatArray(c);
    glLightfv(idLuz, GL_DIFFUSE, c);
    colorEspecular.cloneToFloatArray(c);
    glLightfv(idLuz, GL_SPECULAR, c);

    glLightf(idLuz, GL_CONSTANT_ATTENUATION, (GLfloat) aten_a0);
    glLightf(idLuz, GL_LINEAR_ATTENUATION, (GLfloat) aten_a1);
    glLightf(idLuz, GL_QUADRATIC_ATTENUATION, (GLfloat) aten_a2);

    GLfloat dir[3] = {(GLfloat) direccion_foco[X], (GLfloat) direccion_foco[Y], (GLfloat) direccion_foco[Z]};
    glLightfv(idLuz, GL_SPOT_DIRECTION, dir);
    glLightf(idLuz, GL_SPOT_CUTOFF, (GLfloat) angulo_foco);
    glLightf(idLuz, GL_SPOT_EXPONENT, (GLfloat) exponente_foco);
}

/**
 * Desplaza la luz. Solo cambia la posición: un foco sigue apuntando en la
 * misma dirección
 */
void igvFuenteLuz::mover(double dx, double dy, double dz)
{
    posicion[X] += dx;
    posicion[Y] += dy;
    posicion[Z] += dz;
}
