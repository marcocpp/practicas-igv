#include "igvColor.h"

/**
 * Constructor con las componentes RGB; el alfa vale 1 (opaco)
 */
igvColor::igvColor(double r, double g, double b) : color{r, g, b, 1}
{
}

/**
 * Constructor con las cuatro componentes RGBA
 */
igvColor::igvColor(double r, double g, double b, double a) : color{r, g, b, a}
{
}

/**
 * Acceso a una componente del color
 * @param idx Componente: 0 R, 1 G, 2 B, 3 A
 * @pre Se asume que idx está entre 0 y 3
 */
double& igvColor::operator[](unsigned char idx)
{
    return color[idx];
}

double igvColor::operator[](unsigned char idx) const
{
    return color[idx];
}

/**
 * Copia el color en un array de float de 4 posiciones. El array lo pone
 * quien llama (normalmente uno local), así no hay que liberar memoria
 * @param c Array de destino
 */
void igvColor::cloneToFloatArray(GLfloat c[4]) const
{
    for (int i = 0; i < 4; i++)
    {
        c[i] = (GLfloat) color[i];
    }
}
