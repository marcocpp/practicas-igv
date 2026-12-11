#include <cstdio>
#include <vector>

#include "igvTextura.h"
#include "lodepng.h"

/**
 * Carga una imagen PNG (con lodepng) y crea la textura con ella. Si no se
 * puede leer el fichero se avisa por consola y se crea una textura blanca de
 * 1 x 1, para que el programa siga funcionando
 * @param fichero Ruta de la imagen, relativa al directorio de ejecución
 */
igvTextura::igvTextura(const std::string& fichero)
{
    std::vector<unsigned char> texeles;
    unsigned error = lodepng::decode(texeles, ancho, alto, fichero); // RGBA, 8 bits por canal
    if (error)
    {
        printf("No se puede cargar la textura %s: %s\n", fichero.c_str(), lodepng_error_text(error));
        ancho = alto = 1;
        texeles.assign(4, 255);
    }
    crear(texeles.data());
}

/**
 * Crea por código un tablero de ajedrez de n x n cuadros blancos y negros.
 * Cada cuadro es un téxel, así se nota mucho la diferencia entre los filtros
 * GL_NEAREST (cuadros nítidos) y GL_LINEAR (bordes difuminados)
 * @param n Número de cuadros por lado
 */
igvTextura::igvTextura(unsigned int n)
{
    ancho = alto = n;
    std::vector<unsigned char> texeles(n * n * 4);
    for (unsigned int j = 0; j < n; j++)
    {
        for (unsigned int i = 0; i < n; i++)
        {
            unsigned char c = (i + j) % 2 ? 0 : 255;
            unsigned int k = (j * n + i) * 4;
            texeles[k] = texeles[k + 1] = texeles[k + 2] = c;
            texeles[k + 3] = 255;
        }
    }
    crear(texeles.data());
}

/**
 * Crea la textura de OpenGL con los téxeles RGBA dados y fija sus parámetros
 */
void igvTextura::crear(const unsigned char* texeles)
{
    glGenTextures(1, &idTextura); // 1. nombre de la textura
    glBindTexture(GL_TEXTURE_2D, idTextura); // 2. la hace activa

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ancho, alto, 0
                 , GL_RGBA, GL_UNSIGNED_BYTE, texeles); // 3. copia la imagen a OpenGL

    // 4. el color de la textura se multiplica por el de la iluminación
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // 5. fuera de [0, 1] la textura se repite
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // 6. filtros por defecto (sin mipmaps: si no, la textura no se vería).
    //    La escena los cambia desde el menú
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}

/**
 * Destructor: libera la textura en OpenGL
 */
igvTextura::~igvTextura()
{
    glDeleteTextures(1, &idTextura);
}

/**
 * Enlaza la textura; también hay que tener activo GL_TEXTURE_2D
 */
void igvTextura::aplicar() const
{
    glBindTexture(GL_TEXTURE_2D, idTextura);
}
