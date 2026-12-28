#include <GL/glut.h>
#include <cmath>
#include "config.h"
#include "tank.h"
#include "algae.h"
#include "fish.h"
#include "camera.h"
#include "animation.h"
#include "scene.h"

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

    startAnimation();

    glutMainLoop();

    return 0;
}
