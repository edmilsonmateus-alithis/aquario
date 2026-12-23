#include <GL/glut.h>
#include "tank.h"
#include "config.h"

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

