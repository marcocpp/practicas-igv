#ifndef __IGVMATERIAL
#define __IGVMATERIAL

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include "igvColor.h"

/**
 * Los objetos de esta clase representan las propiedades de un material
 * para el modelo de iluminación de Phong de OpenGL
 */
class igvMaterial
{
private:
    igvColor Ka = {0, 0, 0}; ///< Coeficiente de reflexión ambiental
    igvColor Kd = {0, 0, 0}; ///< Coeficiente de reflexión difusa
    igvColor Ks = {0, 0, 0}; ///< Coeficiente de reflexión especular
    double Ns = 0; ///< Exponente de Phong (0..128)

public:
    igvMaterial() = default;
    igvMaterial(const igvColor& _Ka, const igvColor& _Kd, const igvColor& _Ks, double _Ns);
    ~igvMaterial() = default;

    // Pasa el material a OpenGL (caras delanteras) con emisión nula
    void aplicar() const;

    void set(const igvColor& _Ka, const igvColor& _Kd, const igvColor& _Ks, double _Ns);
};

#endif   // __IGVMATERIAL
