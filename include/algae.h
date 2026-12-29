#ifndef ALGAE_H
#define ALGAE_H

struct Algae
{
    float x;
    float z;

    float height;
    float width;
    float curvature;

    // Orientacao original da planta.
    float rotation;

    // Fase actual da animacao.
    float phase;
};

void drawAlgaes();
void updateAlgae(float deltaTime);

#endif
