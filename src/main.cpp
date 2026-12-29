#include <GL/freeglut.h>
#include "camera.h"
#include "animation.h"
#include "scene.h"
#include "tank.h"

// Processar os eventos do teclado.
static void keyboard(unsigned char key,
                     int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
        // Alternar entre perspectivas.
        case 'v':
        case 'V':
            nextCameraView();
            break;

        // Activar ou desactivar a bomba de ar.
        case 'b':
        case 'B':
            toggleBubbles();
            break;
    }
}

int main(int ac, char *av[])
{
    // Inicializar o FreeGLUT
    glutInit(&ac, av);

    // Configurar o modo de visualização
    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH
    );

    // Configurar e criar a janela
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(150, 50);
    glutCreateWindow("Aquario 3D - Prototipo 2.0");

    // Inicializar o estado grafico do OpenGL
    init();

    // Registar os callbacks
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    // Callbacks da camara Trackball.
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutMouseWheelFunc(mouseWheel);

    // Evitar repeticoes automaticas
    // enquanto a tecla estiver pressionada
    glutIgnoreKeyRepeat(1);

    // Registar o callback do teclado
    glutKeyboardFunc(keyboard);

    // Inicializar o sistema de animacao
    startAnimation();

    // Iniciar o ciclo de eventos
    glutMainLoop();

    return 0;
}
