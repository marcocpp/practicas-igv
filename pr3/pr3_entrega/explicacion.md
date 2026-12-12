# Práctica 3 · Iluminación y texturas

## Miembros del grupo
- **Marco Carofiglio Pajares**
- **José María Valero Palomares**

## Enlace al vídeo: [click aquí](https://drive.google.com/file/d/1NPW7-MrUPLf0d4wqD3pOpzHGC8h5v9rw/view?usp=drive_link)

> Comprobar que el enlace permite descargar el vídeo a cualquier docente.

---

## Resumen

Partimos de la Práctica 2 completa (la caracola, la grúa torre, la selección con el ratón, las transformaciones, la cámara, los viewports y la animación) y le añadimos:

- **Materiales** (Ka, Kd, Ks, Ns) en todos los objetos, con la clase `igvMaterial`, en lugar de fijar el color a mano.
- Un **suelo** hecho con una malla de 70 × 70 quads, con **4 materiales** a elegir desde el menú.
- **4 texturas** para el suelo (una es un tablero de ajedrez generado por código) y la opción de no poner textura.
- Los **filtros** `GL_TEXTURE_MAG_FILTER` y `GL_TEXTURE_MIN_FILTER` (NEAREST / LINEAR), con las 4 combinaciones en el menú.
- **4 luces**: ambiente, puntual, direccional y foco. Todas se encienden y se apagan desde el menú, y la puntual y el foco se mueven en X, Y y Z con el teclado o con el ratón.

| Requisito del enunciado | Dónde está |
|---|---|
| Toda la Práctica 2, ahora con materiales | `igvEscena3D::visualizar()`, `igvGrua::material()` |
| Suelo (quad subdividido) | `igvEscena3D::pintar_quad()`, `pintar_suelo()` |
| 4 materiales del suelo por menú | `igvEscena3D` (constructor), menú *Material del suelo* |
| 4 texturas (una de ajedrez) y sin textura, por menú | `igvTextura`, `igvEscena3D::crear_texturas()`, menú *Textura del suelo* |
| Filtros MAG / MIN (4 opciones) | `igvEscena3D::pintar_suelo()`, menú *Filtros de textura* |
| Luz ambiente, puntual, direccional y foco | `igvFuenteLuz`, `igvEscena3D::aplicar_luces()` |
| Encender / apagar cada luz | menú *Luces (encender / apagar)* |
| Mover la puntual y el foco en X, Y, Z | modos *Mover luz puntual* y *Mover foco* (teclado y ratón) |

---

## Ficheros del proyecto

| Fichero | Contenido |
|---|---|
| `pr3.cpp` | `main()`: crea la ventana, registra los callbacks e inicia el bucle de GLUT |
| `igvInterfaz.h/.cpp` | Ventana, callbacks, menús, modos de teclado (también los de mover luces), selección por color y viewports |
| `igvEscena3D.h/.cpp` | Escena: luces, materiales, texturas, suelo, ejes y los dos modelos |
| `igvColor.h/.cpp` | Color RGBA (nueva) |
| `igvMaterial.h/.cpp` | Material con Ka, Kd, Ks y Ns (nueva) |
| `igvFuenteLuz.h/.cpp` | Luz puntual, direccional o foco; encender, apagar y mover (nueva) |
| `igvTextura.h/.cpp` | Textura desde un PNG o tablero de ajedrez generado (nueva) |
| `lodepng.h/.cpp` | Librería para leer imágenes PNG |
| `igvMallaTriangulos`, `igvCaracola`, `igvGrua`, `igvCamara`, `igvPunto3D` | Los de la Práctica 2 (en la grúa solo cambia `material()`) |
| `texturas/` | `madera.png`, `baldosas.png` y `marmol.png` (128 × 128) |
| `CMakeLists.txt`, `conanfile.py`, `conandata.yml`, `conan_provider.cmake` | Configuración del proyecto |

> Las imágenes se buscan en `texturas/` probando desde el directorio de ejecución hacia arriba (`texturas/`, `../texturas/`, …), así funciona tanto si se ejecuta desde la carpeta del proyecto como desde `cmake-build-debug`. Si no se encuentra una imagen se avisa por consola y el suelo se ve sin esa textura.

---

## 1. De la Práctica 2 a la Práctica 3: materiales

Con `GL_LIGHTING` activo, el color de un objeto sale de su material y de las luces. Cada parte tiene ahora su `igvMaterial`, y `aplicar()` se llama justo antes de pintarla:

```cpp
void igvMaterial::aplicar() const
{
    GLfloat c[4];
    Ka.cloneToFloatArray(c);  glMaterialfv(GL_FRONT, GL_AMBIENT, c);
    Kd.cloneToFloatArray(c);  glMaterialfv(GL_FRONT, GL_DIFFUSE, c);
    Ks.cloneToFloatArray(c);  glMaterialfv(GL_FRONT, GL_SPECULAR, c);
    glMaterialf(GL_FRONT, GL_SHININESS, Ns);
    GLfloat emision[] = {0, 0, 0, 1};
    glMaterialfv(GL_FRONT, GL_EMISSION, emision);  // el objeto no emite luz
}
```

- **Caracola**: un material crema con un brillo suave (`matMalla`).
- **Grúa**: `igvGrua::material(parte, r, g, b)` crea el material de cada pieza a partir de su color: Kd = color, **Ka = 0,35 · Kd** (para que lo que no recibe luz directa no quede negro), Ks gris y Ns = 25. La parte seleccionada se sigue viendo en amarillo, y es lo único que lleva algo de emisión, para que se distinga aunque no le dé la luz.
- La **emisión** solo se usa en lo que se tiene que ver siempre igual: las esferas que marcan dónde están la luz puntual y el foco. El siguiente `aplicar()` la vuelve a poner a 0.
- `cloneToFloatArray()` escribe en un array que pone quien llama (uno local), en vez de devolver un `new float[4]`, así no hay que liberar memoria en cada fotograma.

### La selección con el ratón

Sigue funcionando igual que en la P2. En la pasada de selección se desactivan `GL_LIGHTING`, `GL_TEXTURE_2D` y `GL_DITHER` para que el color leído con `glReadPixels` sea exactamente el identificador de la parte. El suelo se pinta en negro y sin textura (no se puede seleccionar) y las marcas de las luces no se pintan.

---

## 2. El suelo y sus materiales

El suelo es un cuadrado de 14 × 14 en y = 0, hecho con una **malla de 70 × 70 quads** (5041 vértices). OpenGL calcula la iluminación solo en los vértices e interpola, así que con un único quad no se vería ni el brillo especular ni el círculo del foco.

```cpp
glNormal3f(0, 1, 0);
glBegin(GL_QUADS);
for (int i = 0; i < div_x; i++)
    for (int j = 0; j < div_z; j++)
    {
        // x0, x1, z0, z1: esquinas del quad (i, j); s, t: coordenadas de textura
        glTexCoord2f(s0, t0); glVertex3f(x0, 0, z0);
        glTexCoord2f(s0, t1); glVertex3f(x0, 0, z1);
        glTexCoord2f(s1, t1); glVertex3f(x1, 0, z1);
        glTexCoord2f(s1, t0); glVertex3f(x1, 0, z0);  // antihorario visto desde arriba
    }
glEnd();
```

Los 4 materiales se crean en el constructor de la escena y se elige uno con el menú (`setMaterialSuelo()`):

| Material | Ka | Kd | Ks | Ns |
|---|---|---|---|---|
| Plástico rojo | (0,15; 0; 0) | (0,5; 0; 0) | (0,5; 0; 0) | 120 |
| Latón | (0,33; 0,22; 0,03) | (0,78; 0,57; 0,11) | (0,99; 0,94; 0,81) | 28 |
| Goma verde | (0; 0,05; 0) | (0,4; 0,5; 0,4) | (0,04; 0,7; 0,04) | 10 |
| Blanco mate | (0,2; 0,2; 0,2) | (0,8; 0,8; 0,8) | (0; 0; 0) | 0 |

Con Ns alto el brillo es pequeño y nítido (plástico rojo) y con Ns bajo es ancho (goma). El blanco mate no tiene brillo (Ks = 0), y es el que hay al arrancar porque con él las texturas se ven con sus colores.

---

## 3. Texturas

`igvTextura` tiene dos constructores:

- `igvTextura(fichero)`: lee un PNG con `lodepng::decode` (RGBA, 8 bits).
- `igvTextura(n)`: genera por código un **tablero de ajedrez** de n × n cuadros blancos y negros, un téxel por cuadro.

Los dos acaban en `crear()`, que hace `glGenTextures`, `glBindTexture`, `glTexImage2D`, pone el modo `GL_MODULATE` y la repetición `GL_REPEAT` en S y T.

Las 4 texturas son: **tablero de ajedrez** (8 × 8), **madera**, **baldosas** y **mármol**. Se crean **una sola vez**, la primera vez que se llama a `visualizar()` (hace falta que ya exista el contexto de OpenGL), y después solo se cambia de una a otra con `glBindTexture`. Se liberan en el destructor de la escena.

- **Coordenadas (s, t)**: `s = 4 · (x − x_ini) / 14` y `t = 4 · (z − z_ini) / 14`, así cada textura se repite 4 veces en cada eje del suelo.
- **GL_MODULATE**: el color final es iluminación × téxel, por eso las luces se siguen viendo encima de la textura. Con el plástico rojo los cuadros blancos salen rojos (blanco × rojo = rojo); con el blanco mate se ven los colores de la imagen.
- La textura solo se activa para el suelo: después de pintarlo se hace `glDisable(GL_TEXTURE_2D)`, si no los modelos usarían la última textura.

---

## 4. Filtros de textura

```cpp
texturas[tex_suelo]->aplicar();  // bind
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filtro_mag);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filtro_min);
```

Los filtros son parámetros de **cada textura**, no un estado global, por eso se fijan justo después del bind: así la textura elegida usa siempre los filtros del menú. El menú tiene las 4 combinaciones (MAG NEAREST/LINEAR × MIN NEAREST/LINEAR). No se usan mipmaps, por eso MIN solo admite NEAREST o LINEAR.

- **MAG** (la textura se ve de cerca, un téxel ocupa varios píxeles): con NEAREST los cuadros del tablero tienen bordes nítidos; con LINEAR se difuminan.
- **MIN** (se ve de lejos, muchos téxeles por píxel): con NEAREST aparece más parpadeo y moiré al fondo del suelo; con LINEAR algo menos.

La diferencia se ve mejor con el **tablero de ajedrez** (solo 8 × 8 téxeles), la cámara en **perspectiva** (`p`) y haciendo zoom (`+`) hacia el suelo.

---

## 5. Luces

`igvFuenteLuz::aplicar()` hace `glEnable(idLuz)` y pasa todos los parámetros con `glLightfv` / `glLightf` si la luz está encendida, o `glDisable(idLuz)` si está apagada. Las luces se aplican al principio de `visualizar()`, **después de fijar la cámara** y fuera de las transformaciones de los modelos: como `GL_POSITION` se multiplica por la matriz de modelado-vista, así quedan fijas en el mundo.

| Luz | OpenGL | Posición / dirección | Colores y parámetros |
|---|---|---|---|
| Ambiente | `glLightModelfv(GL_LIGHT_MODEL_AMBIENT)` | — | (0,25; 0,25; 0,25), o negro al apagarla |
| Puntual | `GL_LIGHT0`, w = 1 | (2; 5; 3,5), encima de los modelos | Id blanco cálido, atenuación (1; 0,05; 0,01) |
| Foco | `GL_LIGHT1`, w = 1 + `GL_SPOT_*` | (2,5; 2,8; −3), apuntando a (0, −1, 0) | cutoff 30°, exponente 6, sin atenuación |
| Direccional | `GL_LIGHT2`, w = 0 | dirección hacia la luz (−1; 1,5; −1) | tenue y azulada, sin especular |

- La **direccional** necesita w = 0. Para eso `igvFuenteLuz` tiene un atributo `direccional` (se pone con su propio constructor) y `aplicar()` monta el array de posición con `w = direccional ? 0 : 1`.
- El **foco** apunta a una zona libre del suelo para que se vea su círculo entero. Al moverlo solo cambia la posición: la dirección sigue siendo (0, −1, 0), así que el círculo se desplaza con él y se hace más grande al subirlo.
- La **direccional** viene del lado contrario a la puntual y rellena las sombras con un tono distinto.
- La puntual y el foco tienen una **esfera** que marca dónde están (amarilla la puntual, naranja el foco, gris si están apagadas).

### Encender, apagar y mover

- Menú *Luces (encender / apagar)*: cada entrada alterna su luz (`igvEscena3D::alternarLuz()`) y muestra su estado con `[x]` o `[ ]`.
- Menú *Modo del teclado* → *Mover luz puntual* o *Mover foco* (o la tecla `c`). En esos modos:
  - **Cursores**: izquierda/derecha mueven la luz en X y arriba/abajo en Y (0,2 por pulsación).
  - **RePág / AvPág**: mueven la luz en Z.
  - **Arrastrar con el botón izquierdo**: izquierda-derecha mueve en X y arriba-abajo en Z. Si se empieza el arrastre con **Mayús** pulsada, arriba-abajo mueve en Y.
- La posición de la luz que se está moviendo aparece en el título de la ventana.

---

## 6. Menús y uso del programa

### Menú (botón derecho)

| Submenú | Opciones |
|---|---|
| Material del suelo | Plastico rojo, Laton, Goma verde, Blanco mate |
| Textura del suelo | Sin textura, Tablero de ajedrez, Madera, Baldosas, Marmol |
| Filtros de textura | MAG NEAREST / MIN NEAREST, NEAREST / LINEAR, LINEAR / NEAREST, LINEAR / LINEAR |
| Luces (encender / apagar) | Ambiente, Puntual, Direccional, Foco |
| Sombreado de la caracola | Plano, Gouraud, array de normales (P2) |
| Articulaciones de la grua | Con teclado / con raton (P2) |
| Modo del teclado | Transformar modelos, Mover articulaciones, Mover camara, Mover luz puntual, Mover foco |
| Animacion | Animar escena, Orbitar camara (P2) |
| Vistas | Siguiente vista, Cuatro vistas, Proyeccion, Ejes (P1) |

La opción activa de cada grupo se marca con `(*)` y las luces encendidas con `[x]`. Los textos van sin tildes porque GLUT no las muestra bien. Cada grupo de opciones tiene su rango de números (100–103 materiales, 110–114 texturas, 120–123 filtros, 130–133 luces).

### Teclado y ratón según el modo

| Modo | Cursores | RePág / AvPág | Arrastre del ratón | Otras teclas |
|---|---|---|---|---|
| Transformar modelos (P1) | traslación en X y Z | — | — | 1 / 2 modelo, x X y Y z Z, s S, u U |
| Mover articulaciones (P2) | grado de libertad de la parte | — | mover la parte (modo ratón) | 1–5 parte |
| Mover camara (P1) | órbita y cabeceo | — | — | y Y paneo |
| Mover luz puntual | X e Y de la luz | Z de la luz | X y Z (Mayús: Y) | — |
| Mover foco | X e Y del foco | Z del foco | X y Z (Mayús: Y) | — |
| Siempre | — | — | — | c modo, r, a, o, g, p, + −, f F n N b B, v, w, e, h, ESC |

Las teclas nuevas no pisan ninguna de la P1 ni de la P2: los modos de mover luces solo usan los cursores, RePág / AvPág y el ratón. El modo actual se ve en el título de la ventana y la ayuda completa sale por consola con `h`.

---

## Compilación

El proyecto se compila igual que la Práctica 2 (CMake + Conan con FreeGLUT). Hay que dejar la carpeta `texturas/` junto al resto de ficheros del proyecto.
