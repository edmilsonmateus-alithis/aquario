#ifndef CAMERA_H
#define CAMERA_H

// Actualizar a perspectiva da janela.
void reshape(int width, int height);

// Aplicar a posicao actual da camara.
void applyCamera();

// Detectar os eventos dos botoes do rato.
void mouseButton(int button, int state,
                 int x, int y);

// Detectar o movimento do rato.
void mouseMotion(int x, int y);

// Controlar o zoom atraves da roda do rato.
void mouseWheel(int wheel, int direction,
                int x, int y);

// Actualizar suavemente o zoom da camara.
void updateCamera(float deltaTime);

// Alternar entre perspectivas predefinidas
void nextCameraView();

#endif
