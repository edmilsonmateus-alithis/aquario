#ifndef TANK_H
#define TANK_H

// Renderizacao do aquario.
void drawTank();
void drawSand();
void drawTankGlass();

// Sistema de bolhas.
void initBubbles();
void updateBubbles(float deltaTime);
void drawBubbles();

// Activar ou desactivar a bomba de ar.
void toggleBubbles();

#endif
