#include <GL/glut.h>
#include "algae.h"
#include <cmath>
#include "config.h"

static Algae algae[ALGAE_COUNT] =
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

static void drawAlgaeLeaf(float height,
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


static void drawAlgae(float height,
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
