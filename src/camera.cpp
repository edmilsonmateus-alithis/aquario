#include <GL/glut.h>
#include "camera.h"

void applyCamera()
{
    /* Visão padrão */
    gluLookAt(
        14.0, 10.0, 16.0,
        0.0, 3.0,  0.0,
        0.0, 1.0,  0.0
    );

    /* Visão de Cima
    gluLookAt(
        0.0, 20.0,  0.0,
        0.0,  3.0,  0.0,
        0.0,  0.0, -1.0
    );
    */
}

void reshape(int width, int height)
{
    if (height == 0)
        height = 1;

    float aspect = (float)width / height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, aspect, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}
