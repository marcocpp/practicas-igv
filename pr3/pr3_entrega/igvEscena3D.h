#ifndef __IGVESCENA3D
#define __IGVESCENA3D

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include "igvMallaTriangulos.h"
#include "igvGrua.h"
#include "igvMaterial.h"
#include "igvTextura.h"
#include "igvFuenteLuz.h"

/// Modelos de la escena a los que se aplican las transformaciones de la P1
enum ModeloEscena
{
    MODELO_MALLA = 0 ///< La caracola (malla de triángulos paramétrica)
    , MODELO_GRUA = 1 ///< La grúa (modelo articulado)
};

const int NUM_MODELOS = 2;

const int NUM_MATERIALES = 4; ///< Materiales predefinidos del suelo
const int NUM_TEXTURAS = 4; ///< Texturas predefinidas del suelo
const int SIN_TEXTURA = -1; ///< Valor de tex_suelo cuando no se aplica textura

/// Luces de la escena que se encienden, se apagan o se mueven desde la interfaz
enum LuzEscena
{
    LUZ_AMBIENTE, LUZ_PUNTUAL, LUZ_DIRECCIONAL, LUZ_FOCO
};

/**
 * Los objetos de esta clase representan la escena 3D: el suelo, la malla
 * paramétrica (caracola), el modelo articulado (grúa) y las luces. Cada
 * modelo tiene sus propias transformaciones geométricas, como los objetos de
 * la Práctica 1.
 */
class igvEscena3D
{
private:
    bool ejes = true; ///< Indica si hay que dibujar los ejes coordenados

    igvMallaTriangulos* malla = nullptr; ///< Malla paramétrica (una igvCaracola)
    igvGrua grua; ///< Modelo articulado

    int modeloSel = MODELO_MALLA; ///< Modelo al que afectan las transformaciones

    // Transformaciones acumuladas de cada modelo (Práctica 1), M = T * S * R
    // Posición inicial: la caracola (escala 1.3) apoyada en el suelo y fuera del
    // alcance de la pluma de la grúa durante la animación
    double tx[NUM_MODELOS] = {4.0, -2.0}, ty[NUM_MODELOS] = {0.55, 0}, tz[NUM_MODELOS] = {2.6, -0.8};
    double rx[NUM_MODELOS] = {0, 0}, ry[NUM_MODELOS] = {-40, 0}, rz[NUM_MODELOS] = {0, 0};
    double esc[NUM_MODELOS] = {1.3, 1};

    float giroMalla = 0; ///< Giro de la caracola durante la animación

    // Materiales
    igvMaterial matMalla; ///< Material de la caracola
    igvMaterial materiales[NUM_MATERIALES]; ///< Materiales del suelo
    int mat_suelo = 3; ///< Material del suelo elegido (empieza en blanco mate)

    // Texturas: se crean la primera vez que se visualiza (hace falta el contexto de OpenGL)
    igvTextura* texturas[NUM_TEXTURAS] = {nullptr};
    int tex_suelo = 0; ///< Textura del suelo elegida o SIN_TEXTURA
    GLint filtro_mag = GL_NEAREST; ///< GL_TEXTURE_MAG_FILTER del suelo
    GLint filtro_min = GL_LINEAR; ///< GL_TEXTURE_MIN_FILTER del suelo

    // Luces
    bool ambiente = true; ///< Luz ambiente global encendida
    igvFuenteLuz puntual; ///< Luz puntual (GL_LIGHT0)
    igvFuenteLuz foco; ///< Foco (GL_LIGHT1)
    igvFuenteLuz direccional; ///< Luz direccional (GL_LIGHT2)

    void aplicar_transformaciones(int i);
    void aplicar_luces();
    void crear_texturas();
    void pintar_ejes();
    void pintar_quad(int div_x, int div_z);
    void pintar_suelo(bool seleccion);
    void pintar_marca_luz(const igvFuenteLuz& luz, float r, float g, float b);

public:
    igvEscena3D();
    ~igvEscena3D();

    // Para no copiar los punteros a la malla y a las texturas
    igvEscena3D(const igvEscena3D&) = delete;
    igvEscena3D& operator=(const igvEscena3D&) = delete;

    // Dibuja la escena. seleccion = true: pasada de selección por color
    void visualizar(bool seleccion = false);

    // Transformaciones de la Práctica 1 sobre el modelo seleccionado
    void seleccionar(int i);
    int get_seleccionado() const { return modeloSel; }
    void trasladar(double dx, double dy, double dz);
    void rotar(double ax, double ay, double az);
    void escalar(double factor);

    // Animación automática de la escena
    void animar(float dt);

    igvMallaTriangulos* getMalla() { return malla; }
    igvGrua& getGrua() { return grua; }

    bool get_ejes();
    void set_ejes(bool _ejes);

    // Suelo: material, textura y filtros
    void setMaterialSuelo(int i);
    int getMaterialSuelo() const { return mat_suelo; }
    void setTexturaSuelo(int i);
    int getTexturaSuelo() const { return tex_suelo; }
    void setFiltros(GLint mag, GLint min);
    GLint getFiltroMag() const { return filtro_mag; }
    GLint getFiltroMin() const { return filtro_min; }

    // Luces
    void alternarLuz(LuzEscena luz);
    bool luzEncendida(LuzEscena luz) const;
    igvFuenteLuz& getPuntual() { return puntual; }
    igvFuenteLuz& getFoco() { return foco; }
};

#endif   // __IGVESCENA3D
