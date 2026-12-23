#include <GL/glut.h>
#include <cmath>

const float PI = 3.14159265358979323846f;
const float TWO_PI = 2.0f * PI;

const int TIMER_INTERVAL = 16;

const int ALGAE_COUNT = 5;
const int LEAF_COUNT = 5;
const int LEAF_SEGMENTS = 16;

const float GLASS_R = 0.55f;
const float GLASS_G = 0.85f;
const float GLASS_B = 0.75f;
const float GLASS_ALPHA = 0.20f;

struct TailAnimation
{
    float amplitude;
    float frequency;
    float phase;
};

struct CircularTrajectory
{
    float centerX;
    float centerZ;

    float radius;
    float orbitAngle;
    float angularSpeed;
};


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

    CircularTrajectory trajectory;
    TailAnimation tailAnimation;
};


struct Algae
{
    float x;
    float z;

    float height;
    float width;
    float curvature;

    float rotation;
};


const int FISH_COUNT = 4;

Fish fishes[FISH_COUNT] =
{
    // Peixe 1 - Laranja
    {
        -2.5f, 4.0f, -1.2f,
         0.0f, 0.0f,
         1.0f, 0.55f, 0.10f,

        // CircularTrajectory
        {
            -2.5f, 0.0f,
             1.2f,
             270.0f * PI / 180.0f,
             0.6f
        },

        // TailAnimation
        {
            20.0f,
            1.50f,
            0.0f * PI / 180.0f
        }
    },

    // Peixe 2 - Vermelho
    {
        2.5f, 4.0f, 1.2f,
        180.0f, 0.0f,
        0.92f, 0.25f, 0.25f,

        // CircularTrajectory
        {
            2.5f, 0.0f,
            1.2f,
            90.0f * PI / 180.0f,
            0.6f
        },

        // TailAnimation
        {
            20.0f,
            1.70f,
            90.0f * PI / 180.0f
        }
    },

    // Peixe 3 - Amarelo
    {
        -2.5f, 2.0f, 1.2f,
         0.0f, 0.0f,
         0.96f, 0.83f, 0.28f,

        // CircularTrajectory
        {
            -2.5f, 0.0f,
             1.2f,
             90.0f * PI / 180.0f,
            -0.7f
        },

        // TailAnimation
        {
            20.0f,
            1.80f,
            180.0f * PI / 180.0f
        }
    },

    // Peixe 4 - Azul
    {
        2.5f, 2.0f, -1.2f,
        180.0f, 0.0f,
        0.21f, 0.49f, 0.87f,

        // CircularTrajectory
        {
            2.5f, 0.0f,
            1.2f,
            270.0f * PI / 180.0f,
            -0.7f
        },

        // TailAnimation
        {
            20.0f,
            2.00f,
            270.0f * PI / 180.0f
        }
    }
};


Algae algae[ALGAE_COUNT] =
{
    // Alga 1
    {-4.2f, -2.2f, 1.4f, 0.25f, 0.25f, 0.0f},

    // Alga 2
    { 4.2f, -2.2f, 1.4f, 0.25f, 0.25f, 30.0f},

    // Alga 3
    {-4.2f,  2.2f, 1.4f, 0.25f, 0.25f, 60.0f},

    // Alga 4
    { 4.2f,  2.2f, 1.4f, 0.25f, 0.25f, 90.0f},

    // Alga 5
    { 0.0f,  2.2f, 1.4f, 0.25f, 0.25f, 120.0f}
};


int lastTime = 0;


void drawAlgaeLeaf(float height,
                   float width,
                   float curvature)
{
    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= LEAF_SEGMENTS; i++)
    {
        // Parametro entre 0 e 1
        float u = static_cast<float>(i)
                / LEAF_SEGMENTS;

        // Altura
        float y = height * u;

        // Curvatura
        float x = curvature *
                  std::sin(TWO_PI * u);

        // Largura variavel
        float w = width *
                  std::sin(PI * u);

        // Garantir extremidades exactas
        if (i == 0 || i == LEAF_SEGMENTS)
        {
            x = 0.0f;
            w = 0.0f;
        }

        // Vertice esquerdo
        glVertex3f(x - w / 2.0f, y, 0.0f);

        // Vertice direito
        glVertex3f(x + w / 2.0f, y, 0.0f);
    }

    glEnd();
}


void drawAlgae(float height,
               float width,
               float curvature)
{
    const float colors[LEAF_COUNT][3] =
    {
        {0.12f, 0.47f, 0.26f},
        {0.15f, 0.61f, 0.33f},
        {0.21f, 0.68f, 0.36f},
        {0.26f, 0.74f, 0.40f},
        {0.34f, 0.77f, 0.47f}
    };

    const float heightFactors[LEAF_COUNT] =
    {
        1.00f,
        0.85f,
        0.95f,
        0.75f,
        0.90f
    };

    for (int i = 0; i < LEAF_COUNT; i++)
    {
        glPushMatrix();

            // Distribuicao angular das folhas
            float angle = i *
                (360.0f / LEAF_COUNT);

            glRotatef(
                angle,
                0.0f, 1.0f, 0.0f
            );

            // Cor individual
            glColor3f(
                colors[i][0],
                colors[i][1],
                colors[i][2]
            );

            // Construir uma folha
            drawAlgaeLeaf(
                height * heightFactors[i],
                width,
                curvature
            );

        glPopMatrix();
    }
}

void drawAlgaes()
{
    for (int i = 0; i < ALGAE_COUNT; i++)
    {
        const Algae &plant = algae[i];

        glPushMatrix();

            // Posicionar sobre o fundo de areia
            glTranslatef(
                plant.x,
                0.0f,
                plant.z
            );

            // Orientacao da planta completa
            glRotatef(
                plant.rotation,
                0.0f, 1.0f, 0.0f
            );

            // Construir a planta
            drawAlgae(
                plant.height,
                plant.width,
                plant.curvature
            );

        glPopMatrix();
    }
}

void drawFishBody(float r, float g, float b)
{
    glColor3f(r, g, b);

    glPushMatrix();

        glScalef(0.60f, 0.30f, 0.23f);
        glutSolidSphere(1.0, 24, 24);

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

void updateTails(float deltaTime)
{
    for (int i = 0; i < FISH_COUNT; i++)
    {
        Fish &fish = fishes[i];

        TailAnimation &animation =
            fish.tailAnimation;

        // Actualizar a fase da oscilacao
        animation.phase +=
            TWO_PI * animation.frequency * deltaTime;

        // Normalizar a fase entre 0 e 2PI
        animation.phase = std::fmod(
            animation.phase,
            TWO_PI
        );

        if (animation.phase < 0.0f)
            animation.phase += TWO_PI;

        // Calcular o angulo actual da cauda
        fish.tailAngle =
            animation.amplitude *
            std::sin(animation.phase);
    }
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

void updateFishes(float deltaTime)
{
    for (int i = 0; i < FISH_COUNT; i++)
    {
        Fish &fish = fishes[i];

        CircularTrajectory &trajectory =
            fish.trajectory;

        // Actualizar o angulo da trajectoria
        trajectory.orbitAngle +=
            trajectory.angularSpeed * deltaTime;

        // Manter o angulo entre 0 e 2PI
        trajectory.orbitAngle = std::fmod(
            trajectory.orbitAngle,
            TWO_PI
        );

        if (trajectory.orbitAngle < 0.0f)
            trajectory.orbitAngle += TWO_PI;

        // Calcular seno e cosseno
        float cosAngle =
            std::cos(trajectory.orbitAngle);

        float sinAngle =
            std::sin(trajectory.orbitAngle);

        // Actualizar a posicao circular
        fish.x = trajectory.centerX
               + trajectory.radius * cosAngle;

        fish.z = trajectory.centerZ
               + trajectory.radius * sinAngle;

        // Calcular o vector velocidade
        float vx = -trajectory.radius
                 * trajectory.angularSpeed
                 * sinAngle;

        float vz = trajectory.radius
                 * trajectory.angularSpeed
                 * cosAngle;

        // Orientar o peixe na direccao do movimento
        fish.rotation =
            std::atan2(-vz, vx) * 180.0f / PI;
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

void drawTankGlass()
{
    // Activar a transparencia
    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    // Desactivar a escrita de profundidade
    glDepthMask(GL_FALSE);

    // Definir a cor RGBA do vidro
    glColor4f(
        GLASS_R,
        GLASS_G,
        GLASS_B,
        GLASS_ALPHA
    );

    glBegin(GL_QUADS);

        // PAREDE ESQUERDA - X = -5
        // D, A, E, H
        glVertex3f(-5.0f, 0.0f, -3.0f);
        glVertex3f(-5.0f, 0.0f,  3.0f);
        glVertex3f(-5.0f, 6.0f,  3.0f);
        glVertex3f(-5.0f, 6.0f, -3.0f);


        // PAREDE TRASEIRA - Z = -3
        // D, H, G, C
        glVertex3f(-5.0f, 0.0f, -3.0f);
        glVertex3f(-5.0f, 6.0f, -3.0f);
        glVertex3f( 5.0f, 6.0f, -3.0f);
        glVertex3f( 5.0f, 0.0f, -3.0f);


        // PAREDE DIANTEIRA - Z = +3
        // A, B, F, E
        glVertex3f(-5.0f, 0.0f, 3.0f);
        glVertex3f( 5.0f, 0.0f, 3.0f);
        glVertex3f( 5.0f, 6.0f, 3.0f);
        glVertex3f(-5.0f, 6.0f, 3.0f);


        // PAREDE DIREITA - X = +5
        // B, C, G, F
        glVertex3f(5.0f, 0.0f,  3.0f);
        glVertex3f(5.0f, 0.0f, -3.0f);
        glVertex3f(5.0f, 6.0f, -3.0f);
        glVertex3f(5.0f, 6.0f,  3.0f);

    glEnd();

    // Restaurar a escrita de profundidade
    glDepthMask(GL_TRUE);

    // Desactivar a transparencia
    glDisable(GL_BLEND);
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
