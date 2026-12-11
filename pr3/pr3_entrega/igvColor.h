#ifndef __IGVCOLOR
#define __IGVCOLOR

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

/**
 * Los objetos de esta clase representan colores RGBA
 */
class igvColor
{
protected:
    double color[4] = {0, 0, 0, 1}; ///< Componentes R, G, B y A

public:
    igvColor() = default;
    igvColor(double r, double g, double b); // alfa = 1
    igvColor(double r, double g, double b, double a);
    ~igvColor() = default;

    double& operator[](unsigned char idx);
    double operator[](unsigned char idx) const;

    // Copia el color en un array de 4 float, como lo piden glLightfv y glMaterialfv
    void cloneToFloatArray(GLfloat c[4]) const;
};

#endif   // __IGVCOLOR
