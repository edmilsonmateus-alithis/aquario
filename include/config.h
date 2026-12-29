#ifndef CONFIG_H
#define CONFIG_H

// Math
const float PI = 3.14159265358979323846f;
const float TWO_PI = 2.0f * PI;

// Intervalo pretendido entre actualizacoes,
// em milissegundos. O tempo real decorrido
// e calculado atraves do deltaTime.
const int TIMER_INTERVAL = 16;

// Algae
const int ALGAE_COUNT = 5;
const int LEAF_COUNT = 5;
const int LEAF_SEGMENTS = 16;
const float ALGAE_SPREAD = 0.60f;

// Algae animation
const float ALGAE_AMPLITUDE = 10.0f;
const float ALGAE_FREQUENCY = 0.5f;
const float LEAF_PHASE_STEP = TWO_PI / LEAF_COUNT;

// Tramsparency
const float GLASS_R = 0.55f;
const float GLASS_G = 0.85f;
const float GLASS_B = 0.75f;
const float GLASS_ALPHA = 0.20f;

// Fishes
const int FISH_COUNT = 4;

// Bubbles
const int BUBBLE_COUNT = 24;
const int BUBBLE_SLICES = 16;
const int BUBBLE_STACKS = 16;

// Bubbles animation
const float BUBBLE_SURFACE_Y = 6.0f;

// Bubble emitter
const float BUBBLE_EMITTER_X = -4.5f;
const float BUBBLE_EMITTER_Z = -2.6f;
const float BUBBLE_EMITTER_RADIUS = 0.25f;


// Intervalo em segundos entre reactivacoes
// de bolhas da bomba de ar.
const double BUBBLE_EMISSION_INTERVAL = 0.20;

// Bubble transparency
const float BUBBLE_ALPHA = 0.30f;

// Bubble highlight
const float HIGHLIGHT_ALPHA = 0.75f;
const float HIGHLIGHT_SCALE = 0.20f;

// Camera
const double CAMERA_CENTER_X = 0.0;
const double CAMERA_CENTER_Y = 3.0;
const double CAMERA_CENTER_Z = 0.0;

// Posicao inicial
const double CAMERA_INITIAL_X = 14.0;
const double CAMERA_INITIAL_Y = 10.0;
const double CAMERA_INITIAL_Z = 16.0;

// Limites angulares em graus
const double CAMERA_MIN_AZIMUTH = -90.0;
const double CAMERA_MAX_AZIMUTH = 90.0;

const double CAMERA_MIN_ELEVATION = 0.0;
const double CAMERA_MAX_ELEVATION = 80.0;

// Limites do zoom
const double CAMERA_MIN_DISTANCE = 10.0;
const double CAMERA_MAX_DISTANCE = 35.0;

// Controlo da camara
const double CAMERA_SENSITIVITY = 0.30;

// Camera zoom
const double CAMERA_ZOOM_FACTOR = 1.06;
const double CAMERA_ZOOM_SMOOTHNESS = 12.0;

// Duracao da transicao entre perspectivas
// Valor expresso em segundos
const double CAMERA_TRANSITION_DURATION = 1.20;

// Manter o horizonte nivelado
const bool CAMERA_LOCK_HORIZON = true;

#endif
