#ifndef __IGVFUENTELUZ
#define __IGVFUENTELUZ

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include "igvPunto3D.h"
#include "igvColor.h"

/**
 * Los objetos de esta clase representan fuentes de luz de OpenGL: puntuales,
 * direccionales y focos
 */
class igvFuenteLuz
{
private:
    GLenum idLuz = GL_LIGHT0; ///< Identificador de la luz (GL_LIGHT0 .. GL_LIGHT7)
    igvPunto3D posicion; ///< Posición (o dirección hacia la luz si es direccional)
    bool direccional = false; ///< true: posición con w = 0 (luz en el infinito)

    igvColor colorAmbiente; ///< Componente ambiental de la luz
    igvColor colorDifuso; ///< Componente difusa
    igvColor colorEspecular; ///< Componente especular

    double aten_a0 = 1, aten_a1 = 0, aten_a2 = 0; ///< Atenuación 1 / (a0 + a1 d + a2 d²)

    igvPunto3D direccion_foco = {0, 0, -1}; ///< Dirección del eje del foco
    double angulo_foco = 180; ///< Semiángulo del cono (180: no es un foco)
    double exponente_foco = 0; ///< Concentración de la luz en el eje del foco

    bool encendida = true; ///< La luz está encendida o apagada

public:
    // Luz puntual
    igvFuenteLuz(GLenum _idLuz, const igvPunto3D& _posicion
                 , const igvColor& cAmb, const igvColor& cDif, const igvColor& cEsp
                 , double a0, double a1, double a2);

    // Foco: luz puntual con dirección, ángulo y exponente
    igvFuenteLuz(GLenum _idLuz, const igvPunto3D& _posicion
                 , const igvColor& cAmb, const igvColor& cDif, const igvColor& cEsp
                 , double a0, double a1, double a2
                 , const igvPunto3D& dir_foco, double ang_foco, double exp_foco);

    // Luz direccional: _direccion es la dirección hacia la luz
    igvFuenteLuz(GLenum _idLuz, const igvPunto3D& _direccion
                 , const igvColor& cAmb, const igvColor& cDif, const igvColor& cEsp);

    ~igvFuenteLuz() = default;

    // Pasa la luz a OpenGL; hay que llamarlo después de fijar la cámara
    void aplicar() const;

    void encender() { encendida = true; }
    void apagar() { encendida = false; }
    bool esta_encendida() const { return encendida; }

    // Desplaza la posición (la dirección del foco no cambia)
    void mover(double dx, double dy, double dz);

    const igvPunto3D& getPosicion() const { return posicion; }
};

#endif   // __IGVFUENTELUZ
