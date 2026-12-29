#include <GL/glut.h>
#include "config.h"
#include "fish.h"
#include "algae.h"
#include "tank.h"
#include "camera.h"
#include "animation.h"

// Tempo da ultima actualizacao, em milissegundos.
// Mantem o seu valor entre chamadas do timer.
static int lastTime = 0;

// Callback responsavel pela actualizacao das animacoes.
static void timer(int value)
{
    (void)value;

    // Obter o tempo decorrido desde a inicializacao
    // do FreeGLUT, em milissegundos.
    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    // Calcular o tempo real entre duas actualizacoes
    // consecutivas e converte-lo para segundos.
    float deltaTime =
        (currentTime - lastTime) / 1000.0f;

    // Guardar o tempo actual como referencia
    // para a proxima actualizacao.
    lastTime = currentTime;

    // Actualizar as trajectorias circulares dos peixes
    updateFishes(deltaTime);

    // Actualizar a oscilacao das caudas
    updateTails(deltaTime);

    // Actualizar a oscilacao das algas.
    updateAlgae(deltaTime);

    // Actualizar o movimento ascendente das bolhas.
    updateBubbles(deltaTime);

    // Actualizar suavemente o zoom.
    updateCamera(deltaTime);

    // Solicitar uma nova renderizacao da cena
    glutPostRedisplay();

    // Reagendar o temporizador
    glutTimerFunc(TIMER_INTERVAL, timer, 0);
}

// Inicializar o sistema de animacao temporal.
void startAnimation()
{
    // Sincronizar os estados iniciais dos objectos.
    updateFishes(0.0f);
    updateTails(0.0f);
    updateAlgae(0.0f);

    // Gerar as posicoes iniciais das bolhas.
    initBubbles();

    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(TIMER_INTERVAL, timer, 0);
}
