#include <cstdlib>
#include <stdio.h>
#include <math.h>
#include "igvMallaTriangulos.h"

/**
 * Constructor parametrizado de una malla de tri�ngulos sin normales en los
 * v�rtices
 * @param _num_vertices N�mero de v�rtices de la nueva malla
 * @param _vertices Direcci�n de memoria donde se encuentran almacenadas las
 *        coordenadas (formato X,Y,Z) de los v�rtices. Esta informaci�n se
 *        copia en la nueva malla
 * @param _num_triangulos N�mero de tri�ngulos que forman la malla
 * @param _triangulos �ndices (formato v1, v2, v3) a los v�rtices que forman
 *        cada tri�ngulo. Esta informaci�n se copia en el nuevo objeto
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post La nueva malla almacenar� copias de la informaci�n que se le pasa como
 *       par�metro
 */
igvMallaTriangulos::igvMallaTriangulos(long int _num_vertices, float* _vertices
                                       , long int _num_triangulos
                                       , unsigned int* _triangulos) :
    num_vertices(_num_vertices)
    , num_triangulos(_num_triangulos)
{
    num_vertices = _num_vertices;
    vertices = new float[num_vertices * 3];
    for (long int i = 0; i < (num_vertices * 3); ++i)
    {
        vertices[i] = _vertices[i];
    }

    normales = nullptr;

    num_triangulos = _num_triangulos;
    triangulos = new unsigned int[num_triangulos * 3];
    for (long int i = 0; i < (num_triangulos * 3); ++i)
    {
        triangulos[i] = _triangulos[i];
    }
    gouraud=false;
    usarnormales=false;
}

/**
 * Destructor
 */
igvMallaTriangulos::~igvMallaTriangulos()
{
    if (vertices)
    {
        delete []vertices;
        vertices = nullptr;
    }

    if (normales)
    {
        delete []normales;
        normales = nullptr;
    }

    if (triangulos)
    {
        delete []triangulos;
        triangulos = nullptr;
    }
}

/**
 * M�todo con las llamadas OpenGL para visualizar la malla de tri�ngulos
 */
void igvMallaTriangulos::visualizar()
{
    if (!gouraud)
    {
        glShadeModel(GL_FLAT);
    }
    else
    {
        glShadeModel(GL_SMOOTH);
    }

    glEnable(GL_NORMALIZE);

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices);

    if (usarnormales)
    {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 0, normales);
    }

    glDrawElements(GL_TRIANGLES, num_triangulos * 3, GL_UNSIGNED_INT, triangulos);
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
}

void igvMallaTriangulos::calcularNormalesVertices() {
    // Reservar memoria para las normales e inicializar a 0
    normales = new float[num_vertices * 3];
    for (long int i = 0; i < num_vertices * 3; i++) {
        normales[i] = 0.0;
    }

    // Para cada triángulo, calcular su normal y acumularla en sus vértices
    for (long int t = 0; t < num_triangulos; t++) {
        // Índices de los 3 vértices del triángulo
        unsigned int idx0 = triangulos[t * 3];
        unsigned int idx1 = triangulos[t * 3 + 1];
        unsigned int idx2 = triangulos[t * 3 + 2];

        // Obtener las coordenadas de los 3 vértices
        float v0[3] = {vertices[idx0 * 3], vertices[idx0 * 3 + 1], vertices[idx0 * 3 + 2]};
        float v1[3] = {vertices[idx1 * 3], vertices[idx1 * 3 + 1], vertices[idx1 * 3 + 2]};
        float v2[3] = {vertices[idx2 * 3], vertices[idx2 * 3 + 1], vertices[idx2 * 3 + 2]};

        // Calcular dos vectores del triángulo (aristas)
        float vec1[3] = {v1[0] - v0[0], v1[1] - v0[1], v1[2] - v0[2]};
        float vec2[3] = {v2[0] - v0[0], v2[1] - v0[1], v2[2] - v0[2]};

        // Calcular la normal del triángulo mediante producto vectorial
        float normal[3];
        normal[0] = vec1[1] * vec2[2] - vec1[2] * vec2[1];
        normal[1] = vec1[2] * vec2[0] - vec1[0] * vec2[2];
        normal[2] = vec1[0] * vec2[1] - vec1[1] * vec2[0];

        // Acumular esta normal en los 3 vértices del triángulo
        for (int i = 0; i < 3; i++) {
            normales[idx0 * 3 + i] += normal[i];
            normales[idx1 * 3 + i] += normal[i];
            normales[idx2 * 3 + i] += normal[i];
        }
    }

    // Normalizar todas las normales (hacer que tengan longitud 1)
    for (long int v = 0; v < num_vertices; v++) {
        float nx = normales[v * 3];
        float ny = normales[v * 3 + 1];
        float nz = normales[v * 3 + 2];

        // Calcular la longitud de la normal
        float length = sqrt(nx * nx + ny * ny + nz * nz);

        // Evitar división por cero
        if (length > 0.0) {
            normales[v * 3] /= length;
            normales[v * 3 + 1] /= length;
            normales[v * 3 + 2] /= length;
        }
    }
}

