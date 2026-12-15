#include <GL/glut.h>

struct Fish
{
    float x;
    float y;
    float z;

    float rotation;
    float tailAngle;

    float r;
    float g;
    float b;
};

const int FISH_COUNT = 4;

Fish fishes[FISH_COUNT] =
{
    // Peixe 1 - Laranja
    {-2.5f, 4.0f, -1.2f,
      0.0f, 0.0f,
      1.0f, 0.55f, 0.10f},

    // Peixe 2 - Vermelho
    {2.5f, 4.0f, 1.2f,
     180.0f, 0.0f,
     0.92f, 0.25f, 0.25f},

    // Peixe 3 - Amarelo
    {-2.5f, 2.0f, 1.2f,
      0.0f, 0.0f,
      0.96f, 0.83f, 0.28f},

    // Peixe 4 - Azul
    {2.5f, 2.0f, -1.2f,
     180.0f, 0.0f,
     0.21f, 0.49f, 0.87f}
};

void drawFishBody(float r, float g, float b)
{
    glColor3f(r, g, b);

    glPushMatrix();

        glScalef(0.60f, 0.30f, 0.23f);
        glutSolidSphere(1.0, 24, 24);

    glPopMatrix();
}

void drawFishTail(float tailAngle)
{
    // Garantir os limites da rotacao
    if (tailAngle > 20.0f)
        tailAngle = 20.0f;

    if (tailAngle < -20.0f)
        tailAngle = -20.0f;

    glColor3f(0.85f, 0.35f, 0.05f);

    glPushMatrix();

        // Posicionar o pivot
        glTranslatef(-0.50f, 0.0f, 0.0f);

        // Rotacao local em torno do eixo Y
        glRotatef(tailAngle, 0.0f, 1.0f, 0.0f);

        glBegin(GL_TRIANGLES);

            // Coordenadas locais da cauda
            glVertex3f( 0.00f,  0.00f, 0.0f);
            glVertex3f(-0.50f,  0.40f, 0.0f);
            glVertex3f(-0.50f, -0.40f, 0.0f);

        glEnd();

    glPopMatrix();
}


void drawFishTail(float tailAngle,
                  float r, float g, float b)
{
    // Garantir os limites da rotacao
    if (tailAngle > 20.0f)
        tailAngle = 20.0f;

    if (tailAngle < -20.0f)
        tailAngle = -20.0f;

    glColor3f(r * 0.75f,
              g * 0.75f,
              b * 0.75f);

    glPushMatrix();

        // Posicionar o pivot
        glTranslatef(-0.50f, 0.0f, 0.0f);

        // Rotacao local em torno do eixo Y
        glRotatef(tailAngle, 0.0f, 1.0f, 0.0f);

        glBegin(GL_TRIANGLES);

            // Coordenadas locais da cauda
            glVertex3f( 0.00f,  0.00f, 0.0f);
            glVertex3f(-0.50f,  0.40f, 0.0f);
            glVertex3f(-0.50f, -0.40f, 0.0f);

        glEnd();

    glPopMatrix();
}

void drawFishEyes()
{
    // OLHOS
    glColor3f(1.0f, 1.0f, 1.0f);

    // Olho direito
    glPushMatrix();

        glTranslatef(0.38f, 0.10f, 0.19f);
        glutSolidSphere(0.09, 16, 16);

    glPopMatrix();

    // Olho esquerdo
    glPushMatrix();

        glTranslatef(0.38f, 0.10f, -0.19f);
        glutSolidSphere(0.09, 16, 16);

    glPopMatrix();


    // PUPILAS
    glColor3f(0.0f, 0.0f, 0.0f);

    // Pupila direita
    glPushMatrix();

        glTranslatef(0.40f, 0.10f, 0.25f);
        glutSolidSphere(0.05, 12, 12);

    glPopMatrix();

    // Pupila esquerda
    glPushMatrix();

        glTranslatef(0.40f, 0.10f, -0.25f);
        glutSolidSphere(0.05, 12, 12);

    glPopMatrix();
}

void drawFishFins(float r, float g, float b)
{
    glColor3f(r * 0.75f,
              g * 0.75f,
              b * 0.75f);

    glBegin(GL_TRIANGLES);

        // Barbatana dorsal
        glVertex3f(-0.30f, 0.20f, 0.0f);
        glVertex3f(-0.15f, 0.40f, 0.0f);
        glVertex3f( 0.15f, 0.25f, 0.0f);

        // Barbatana inferior
        glVertex3f(-0.30f, -0.20f, 0.0f);
        glVertex3f(-0.15f, -0.40f, 0.0f);
        glVertex3f( 0.15f, -0.25f, 0.0f);

        // Barbatana lateral direita
        glVertex3f( 0.10f,  0.00f, 0.18f);
        glVertex3f(-0.30f, -0.18f, 0.30f);
        glVertex3f(-0.10f, -0.05f, 0.20f);

        // Barbatana lateral esquerda
        glVertex3f( 0.10f,  0.00f, -0.18f);
        glVertex3f(-0.30f, -0.18f, -0.30f);
        glVertex3f(-0.10f, -0.05f, -0.20f);

    glEnd();
}

void drawFish(float tailAngle,
              float r, float g, float b)
{
    glPushMatrix();

        drawFishBody(r, g, b);
        drawFishTail(tailAngle, r, g, b);
        drawFishEyes();
        drawFishFins(r, g, b);

    glPopMatrix();
}

void drawFishes()
{
    for (int i = 0; i < FISH_COUNT; i++)
    {
        glPushMatrix();

            // Posicao individual
            glTranslatef(
                fishes[i].x,
                fishes[i].y,
                fishes[i].z
            );

            // Orientacao individual
            glRotatef(
                fishes[i].rotation,
                0.0f, 1.0f, 0.0f
            );

            // Desenhar a instancia
            drawFish(
                fishes[i].tailAngle,
                fishes[i].r,
                fishes[i].g,
                fishes[i].b
            );

        glPopMatrix();
    }
}

void drawSand()
{
    // Cor da areia
    glColor3f(0.85f, 0.73f, 0.52f);

    glBegin(GL_QUADS);

        // Vertice A
        glVertex3f(-5.0f, 0.0f, 3.0f);

        // Vertice B
        glVertex3f(5.0f, 0.0f, 3.0f);

        // Vertice C
        glVertex3f(5.0f, 0.0f, -3.0f);

        // Vertice D
        glVertex3f(-5.0f, 0.0f, -3.0f);

    glEnd();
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

    /* Visão padrão*/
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
    drawFishes();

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
