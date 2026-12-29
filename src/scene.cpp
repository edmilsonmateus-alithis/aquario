#include <GL/glut.h>
#include "tank.h"
#include "algae.h"
#include "fish.h"
#include "camera.h"
#include "scene.h"

static void drawAxes()
{
    glLineWidth(2.0f);

    glBegin(GL_LINES);

        // Eixo X - Vermelho
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(5.0f, 0.0f, 0.0f);

        // Eixo Y - Verde
        glColor3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, 5.0f, 0.0f);

        // Eixo Z - Azul
        glColor3f(0.0f, 0.0f, 1.0f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.0f, 0.0f, 5.0f);

    glEnd();
}

// Renderizar os objectos transparentes
// respeitando a ordem de profundidade.
static void drawTransparentObjects()
{
    // Guardar o estado actual do OpenGL.
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_POLYGON_BIT |
        GL_CURRENT_BIT
    );

    // Manter o teste de profundidade activo.
    glEnable(GL_DEPTH_TEST);

    // Activar a seleccao das faces.
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);

    // Desenhar as paredes posteriores.
    glCullFace(GL_FRONT);

    drawTankGlass();

    // Desenhar apenas as faces frontais
    // das esferas.
    glCullFace(GL_BACK);

    // Activar a transparencia das bolhas.
    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    // Suspender a escrita de profundidade.
    glDepthMask(GL_FALSE);

    // Desenhar as bolhas e os reflexos.
    drawBubbles();

    // Desenhar as paredes anteriores.
    drawTankGlass();

    // Restaurar o estado anterior do OpenGL.
    glPopAttrib();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    applyCamera();

    drawAxes();
    drawSand();
    drawTank();

    // Desenhar as plantas estaticas
    drawAlgaes();

    drawFishes();

    // Objectos transparentes
    drawTransparentObjects();

    // Apresentar o fotograma
    glutSwapBuffers();
}

void init()
{
    glClearColor(0.0f, 1.0f, 1.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);
}
