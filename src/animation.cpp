#include <GL/glut.h>
#include "config.h"
#include "fish.h"
#include "animation.h"

static int lastTime = 0;

static void timer(int value)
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

void startAnimation()
{
    updateFishes(0.0f);

    // Sincronizar os angulos iniciais das caudas
    updateTails(0.0f);

    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(TIMER_INTERVAL, timer, 0);
}
