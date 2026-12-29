#include <GL/glut.h>
#include "algae.h"
#include <cmath>
#include "config.h"

static Algae algae[ALGAE_COUNT] =
{
    // Alga 1 - Fase inicial de 0 graus
    {
        -4.2f, -2.2f,
        1.4f, 0.25f, 0.25f,
        0.0f,
        0.0f * PI / 180.0f
    },

    // Alga 2 - Fase inicial de 72 graus
    {
        4.2f, -2.2f,
        1.4f, 0.25f, 0.25f,
        30.0f,
        72.0f * PI / 180.0f
    },

    // Alga 3 - Fase inicial de 144 graus
    {
        -4.2f, 2.2f,
        1.4f, 0.25f, 0.25f,
        60.0f,
        144.0f * PI / 180.0f
    },

    // Alga 4 - Fase inicial de 216 graus
    {
        4.2f, 2.2f,
        1.4f, 0.25f, 0.25f,
        90.0f,
        216.0f * PI / 180.0f
    },

    // Alga 5 - Fase inicial de 288 graus
    {
        0.0f, 2.2f,
        1.4f, 0.25f, 0.25f,
        120.0f,
        288.0f * PI / 180.0f
    }
};

static void drawAlgaeLeaf(float height,
                          float width,
                          float curvature)
{
    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= LEAF_SEGMENTS; i++)
    {
        // Parametro normalizado entre 0 e 1.
        float u = static_cast<float>(i)
                / LEAF_SEGMENTS;

        // Altura do segmento.
        float y = height * u;

        // Afastamento progressivo combinado
        // com a curvatura sinusoidal.
        float x = ALGAE_SPREAD * u +
                  curvature * std::sin(TWO_PI * u);

        // Largura variavel da folha.
        float w = width * std::sin(PI * u);

        // Garantir extremidades com largura nula.
        if (i == 0 || i == LEAF_SEGMENTS)
            w = 0.0f;

        // Vertice esquerdo.
        glVertex3f(x - w / 2.0f, y, 0.0f);

        // Vertice direito.
        glVertex3f(x + w / 2.0f, y, 0.0f);
    }

    glEnd();
}

static void drawAlgae(float height,
                      float width,
                      float curvature,
                      float phase)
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

            // Distribuicao angular das folhas.
            float angle = i *
                (360.0f / LEAF_COUNT);

            glRotatef(
                angle,
                0.0f, 1.0f, 0.0f
            );

            // Calcular a fase individual da folha.
            float leafPhase =
                phase + i * LEAF_PHASE_STEP;

            // Calcular o angulo de oscilacao.
            float swayAngle =
                ALGAE_AMPLITUDE *
                std::sin(leafPhase);

            // Aplicar a oscilacao individual
            // em torno do eixo Z local.
            glRotatef(
                swayAngle,
                0.0f, 0.0f, 1.0f
            );

            // Cor individual da folha.
            glColor3f(
                colors[i][0],
                colors[i][1],
                colors[i][2]
            );

            // Construir a folha.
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

            // Posicionar sobre o fundo de areia.
            glTranslatef(
                plant.x,
                0.0f,
                plant.z
            );

            // Orientacao original da planta.
            glRotatef(
                plant.rotation,
                0.0f, 1.0f, 0.0f
            );

            // Construir a planta com folhas animadas.
            drawAlgae(
                plant.height,
                plant.width,
                plant.curvature,
                plant.phase
            );

        glPopMatrix();
    }
}

void updateAlgae(float deltaTime)
{
    for (int i = 0; i < ALGAE_COUNT; i++)
    {
        Algae &plant = algae[i];

        // Actualizar a fase da animacao
        // considerando o tempo real decorrido.
        plant.phase +=
            TWO_PI * ALGAE_FREQUENCY * deltaTime;

        // Normalizar a fase entre 0 e 2PI.
        plant.phase = std::fmod(
            plant.phase,
            TWO_PI
        );

        if (plant.phase < 0.0f)
            plant.phase += TWO_PI;
    }
}
