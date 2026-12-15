
#include <GL/glut.h>

void drawCube()
{
    glutWireCube(2.0f);
}


void drawTank()
{
    glColor3f(0.6f, 0.8f, 1.0f);
    glLineWidth(2.0f);

    glBegin(GL_LINES);

        // Base inferior (AB, BC, CD, DA)

        // AB
        glVertex3f(-5.0f, 0.0f, 3.0f);
        glVertex3f( 5.0f, 0.0f, 3.0f);

        // BC
        glVertex3f(5.0f, 0.0f,  3.0f);
        glVertex3f(5.0f, 0.0f, -3.0f);

        // CD
        glVertex3f( 5.0f, 0.0f, -3.0f);
        glVertex3f(-5.0f, 0.0f, -3.0f);

        // DA
        glVertex3f(-5.0f, 0.0f, -3.0f);
        glVertex3f(-5.0f, 0.0f,  3.0f);

        // Base superior (EF, FG, GH, HE)

        // EF
        glVertex3f(-5.0f, 6.0f, 3.0f);
        glVertex3f( 5.0f, 6.0f, 3.0f);

        // FG
        glVertex3f(5.0f, 6.0f,  3.0f);
        glVertex3f(5.0f, 6.0f, -3.0f);

        // GH
        glVertex3f( 5.0f, 6.0f, -3.0f);
        glVertex3f(-5.0f, 6.0f, -3.0f);

        // HE
        glVertex3f(-5.0f, 6.0f, -3.0f);
        glVertex3f(-5.0f, 6.0f,  3.0f);

        // Arestas verticais (AE, BF, CG, DH)

        // AE
        glVertex3f(-5.0f, 0.0f, 3.0f);
        glVertex3f(-5.0f, 6.0f, 3.0f);

        // BF
        glVertex3f(5.0f, 0.0f, 3.0f);
        glVertex3f(5.0f, 6.0f, 3.0f);

        // CG
        glVertex3f(5.0f, 0.0f, -3.0f);
        glVertex3f(5.0f, 6.0f, -3.0f);

        // DH
        glVertex3f(-5.0f, 0.0f, -3.0f);
        glVertex3f(-5.0f, 6.0f, -3.0f);

    glEnd();
}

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

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        14.0, 10.0, 16.0,
        0.0, 3.0,  0.0,
        0.0, 1.0,  0.0
    );

    drawAxes();

    drawTank();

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

    glutMainLoop();

    return 0;
}
