#include <GL/glut.h>
#include <cmath>
#include "config.h"
#include "tank.h"
#include "algae.h"
#include "fish.h"


int lastTime = 0;

void drawAxes()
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

void timer(int value)
{
    (void)value;

    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    float deltaTime =
        (currentTime - lastTime) / 1000.0f;

    lastTime = currentTime;

    // Actualizar as trajectorias circulares
    updateFishes(deltaTime);

    // Actualizar a oscilacao das caudas
    updateTails(deltaTime);

    // Solicitar uma nova renderizacao
    glutPostRedisplay();

    // Reagendar o temporizador
    glutTimerFunc(TIMER_INTERVAL, timer, 0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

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

    drawAxes();
    drawSand();
    drawTank();

    // Desenhar as plantas estaticas
    drawAlgaes();

    drawFishes();

    // OBJECTOS TRANSLUCIDOS
    drawTankGlass();

    glutSwapBuffers();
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

void init()
{
    glClearColor(0.0f, 1.0f, 1.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);
}

int main(int ac, char *av[])
{
    glutInit(&ac, av);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(150, 50);

    glutCreateWindow("Aquario 3D - Prototipo 1.0");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    updateFishes(0.0f);

    // Sincronizar os angulos iniciais das caudas
    updateTails(0.0f);

    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(TIMER_INTERVAL, timer, 0);

    glutMainLoop();

    return 0;
}
