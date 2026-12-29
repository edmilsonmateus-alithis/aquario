#include <GL/glut.h>
#include <cmath>
#include "fish.h"
#include "config.h"

static Fish fishes[FISH_COUNT] =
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

static void drawFishBody(float r, float g, float b)
{
    glColor3f(r, g, b);

    glPushMatrix();

        glScalef(0.60f, 0.30f, 0.23f);
        glutSolidSphere(1.0, 24, 24);

    glPopMatrix();
}


static void drawFishTail(float tailAngle,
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

static void drawFishEyes()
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

static void drawFishFins(float r, float g, float b)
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

static void drawFish(float tailAngle,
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

void updateTails(float deltaTime)
{
    for (int i = 0; i < FISH_COUNT; i++)
    {
        Fish &fish = fishes[i];

        TailAnimation &animation =
            fish.tailAnimation;

        // Actualizar a fase da oscilacao em radianos,
        // considerando a frequencia (Hz) e o deltaTime (s).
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

void updateFishes(float deltaTime)
{
    for (int i = 0; i < FISH_COUNT; i++)
    {
        Fish &fish = fishes[i];

        CircularTrajectory &trajectory =
            fish.trajectory;

        // Actualizar o angulo da trajectoria utilizando
        // a velocidade angular (rad/s) e o deltaTime (s).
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
