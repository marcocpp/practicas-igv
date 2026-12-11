#ifndef __IGVTEXTURA
#define __IGVTEXTURA

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include <string>

/**
 * Los objetos de esta clase representan texturas 2D de OpenGL. Hay que
 * crearlos con el contexto de OpenGL ya creado (después de glutCreateWindow)
 */
class igvTextura
{
private:
    GLuint idTextura = 0; ///< Nombre de la textura en OpenGL
    unsigned int alto = 0, ancho = 0; ///< Tamaño de la imagen en téxeles

    void crear(const unsigned char* texeles);

public:
    // Textura a partir de una imagen PNG
    explicit igvTextura(const std::string& fichero);

    // Tablero de ajedrez de n x n cuadros (un téxel por cuadro)
    explicit igvTextura(unsigned int n);

    ~igvTextura();

    // Una textura es un recurso de OpenGL: no se copia
    igvTextura(const igvTextura&) = delete;
    igvTextura& operator=(const igvTextura&) = delete;

    // Enlaza la textura: es la que se usa a partir de ahora
    void aplicar() const;

    unsigned int getAncho() const { return ancho; }
    unsigned int getAlto() const { return alto; }
};

#endif   // __IGVTEXTURA
