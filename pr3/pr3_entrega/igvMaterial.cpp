#include "igvMaterial.h"

/**
 * Constructor con todos los parámetros del material
 * @param _Ka Coeficiente ambiental
 * @param _Kd Coeficiente difuso
 * @param _Ks Coeficiente especular
 * @param _Ns Exponente de Phong
 */
igvMaterial::igvMaterial(const igvColor& _Ka, const igvColor& _Kd, const igvColor& _Ks, double _Ns)
{
    set(_Ka, _Kd, _Ks, _Ns);
}

/**
 * Aplica el material a las caras delanteras de lo que se pinte a continuación.
 * La emisión se pone a 0: el color del objeto sale solo de las luces, aunque
 * antes se haya pintado algo con emisión (las marcas de las luces, el resaltado
 * de la parte seleccionada de la grúa...)
 */
void igvMaterial::aplicar() const
{
    GLfloat c[4];

    Ka.cloneToFloatArray(c);
    glMaterialfv(GL_FRONT, GL_AMBIENT, c);
    Kd.cloneToFloatArray(c);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, c);
    Ks.cloneToFloatArray(c);
    glMaterialfv(GL_FRONT, GL_SPECULAR, c);
    glMaterialf(GL_FRONT, GL_SHININESS, (GLfloat) Ns);

    GLfloat emision[] = {0, 0, 0, 1};
    glMaterialfv(GL_FRONT, GL_EMISSION, emision);
}

/**
 * Cambia los parámetros del material. Ns se limita al rango 0..128 que admite
 * OpenGL (fuera de él glMaterialf da error y no cambia nada)
 */
void igvMaterial::set(const igvColor& _Ka, const igvColor& _Kd, const igvColor& _Ks, double _Ns)
{
    Ka = _Ka;
    Kd = _Kd;
    Ks = _Ks;
    Ns = _Ns < 0 ? 0 : (_Ns > 128 ? 128 : _Ns);
}
