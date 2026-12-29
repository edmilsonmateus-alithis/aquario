#include <GL/glut.h>
#include <cmath>
#include <random>
#include <algorithm>
#include "tank.h"
#include "config.h"

// Representacao de uma bolha tridimensional.
struct Bubble
{
    // Posicao da bolha.
    float x;
    float y;
    float z;

    // Raio da esfera.
    float radius;

    // Velocidade vertical em unidades por segundo.
    float speed;

    // Estado individual da bolha.
    bool active;
};

static Bubble bubbles[BUBBLE_COUNT] =
{
    // X      Y      Z      Raio   Vel.   Activa

    {-4.5f, 0.18f, -2.6f, 0.06f, 0.45f, true},
    {-4.5f, 0.42f, -2.6f, 0.09f, 0.70f, true},
    {-4.5f, 0.66f, -2.6f, 0.07f, 0.55f, true},
    {-4.5f, 0.90f, -2.6f, 0.12f, 0.85f, true},
    {-4.5f, 1.14f, -2.6f, 0.08f, 0.60f, true},
    {-4.5f, 1.38f, -2.6f, 0.10f, 0.50f, true},
    {-4.5f, 1.62f, -2.6f, 0.06f, 0.75f, true},
    {-4.5f, 1.86f, -2.6f, 0.11f, 0.80f, true},

    {-4.5f, 2.10f, -2.6f, 0.10f, 0.65f, true},
    {-4.5f, 2.34f, -2.6f, 0.06f, 0.90f, true},
    {-4.5f, 2.58f, -2.6f, 0.12f, 0.40f, true},
    {-4.5f, 2.82f, -2.6f, 0.08f, 0.70f, true},
    {-4.5f, 3.06f, -2.6f, 0.11f, 0.55f, true},
    {-4.5f, 3.30f, -2.6f, 0.07f, 0.60f, true},
    {-4.5f, 3.54f, -2.6f, 0.09f, 0.85f, true},
    {-4.5f, 3.78f, -2.6f, 0.10f, 0.50f, true},

    {-4.5f, 4.02f, -2.6f, 0.08f, 0.45f, true},
    {-4.5f, 4.26f, -2.6f, 0.11f, 0.75f, true},
    {-4.5f, 4.50f, -2.6f, 0.06f, 0.65f, true},
    {-4.5f, 4.74f, -2.6f, 0.09f, 0.80f, true},
    {-4.5f, 4.98f, -2.6f, 0.12f, 0.90f, true},
    {-4.5f, 5.22f, -2.6f, 0.07f, 0.40f, true},
    {-4.5f, 5.46f, -2.6f, 0.10f, 0.60f, true},
    {-4.5f, 5.70f, -2.6f, 0.08f, 0.55f, true}
};

// Estado inicial da bomba de ar.
static bool bubblesEnabled = true;

// Tempo acumulado para a emissao
// progressiva de novas bolhas.
static double emissionTime = 0.0;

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

// Desenhar uma bolha semi-transparente
// com reflexo especular simulado.
static void drawBubble(const Bubble &bubble)
{
    glPushMatrix();

        // Posicionar a bolha.
        glTranslatef(
            bubble.x,
            bubble.y,
            bubble.z
        );

        // Superficie semi-transparente.
        glColor4f(
            0.86f,
            0.95f,
            1.0f,
            BUBBLE_ALPHA
        );

        glutSolidSphere(
            bubble.radius,
            BUBBLE_SLICES,
            BUBBLE_STACKS
        );

        // Posicionar o reflexo na regiao
        // superior esquerda da bolha.
        glTranslatef(
            -0.35f * bubble.radius,
             0.40f * bubble.radius,
             0.85f * bubble.radius
        );

        // Reflexo branco semi-transparente.
        glColor4f(
            1.0f,
            1.0f,
            1.0f,
            HIGHLIGHT_ALPHA
        );

        glutSolidSphere(
            bubble.radius * HIGHLIGHT_SCALE,
            8,
            8
        );

    glPopMatrix();
}

void drawBubbles()
{
    // Obter a matriz ModelView actual.
    GLfloat m[16];

    glGetFloatv(GL_MODELVIEW_MATRIX, m);

    // Copia temporaria das bolhas activas.
    Bubble view[BUBBLE_COUNT];

    // Quantidade de bolhas activas.
    int activeCount = 0;

    for (const Bubble &b : bubbles)
    {
        // Ignorar bolhas inactivas.
        if (!b.active)
            continue;

        // Reservar a proxima posicao disponivel.
        Bubble &v = view[activeCount++];

        // Copiar os dados da bolha original.
        v = b;

        // Converter as coordenadas do mundo
        // para coordenadas da camara.
        v.x = m[0] * b.x
            + m[4] * b.y
            + m[8] * b.z
            + m[12];

        v.y = m[1] * b.x
            + m[5] * b.y
            + m[9] * b.z
            + m[13];

        v.z = m[2] * b.x
            + m[6] * b.y
            + m[10] * b.z
            + m[14];
    }

    // Terminar se nao existirem bolhas activas.
    if (activeCount == 0)
        return;

    // Ordenar apenas as bolhas activas,
    // da mais distante para a mais proxima.
    std::sort(
        view,
        view + activeCount,
        [](const Bubble &a, const Bubble &b)
        {
            return a.z < b.z;
        }
    );

    glPushMatrix();

        // As coordenadas ja foram convertidas
        // para o sistema da camara.
        glLoadIdentity();

        // Renderizar apenas as bolhas activas.
        for (int i = 0; i < activeCount; i++)
        {
            drawBubble(view[i]);
        }

    glPopMatrix();
}

static float randomFloat()
{
    // Gerador de numeros pseudo-aleatorios.
    static std::mt19937 generator(
        std::random_device{}()
    );

    // Distribuicao uniforme entre 0 e 1.
    static std::uniform_real_distribution<float>
        distribution(0.0f, 1.0f);

    return distribution(generator);
}

static void generateBubblePosition(Bubble &bubble)
{
    // Gerar um angulo aleatorio em radianos.
    float angle = TWO_PI * randomFloat();

    // Gerar uma distancia uniforme na area circular.
    float distance = BUBBLE_EMITTER_RADIUS
                   * std::sqrt(randomFloat());

    // Converter coordenadas polares em cartesianas.
    bubble.x = BUBBLE_EMITTER_X
             + distance * std::cos(angle);

    bubble.z = BUBBLE_EMITTER_Z
             + distance * std::sin(angle);
}

void initBubbles()
{
    // Inicializar a bomba de ar ligada.
    bubblesEnabled = true;

    // Reiniciar o contador de emissao.
    emissionTime = 0.0;

    for (Bubble &bubble : bubbles)
    {
        // Gerar a posicao inicial dentro
        // da zona circular do emissor.
        generateBubblePosition(bubble);

        // Activar a bolha.
        bubble.active = true;
    }
}

void toggleBubbles()
{
    // Inverter o estado da bomba de ar.
    bubblesEnabled = !bubblesEnabled;

    // Reiniciar a contagem para a proxima emissao.
    emissionTime = 0.0;
}

// Actualizar o movimento de uma unica bolha.
static void riseBubble(Bubble &bubble,
                       double seconds)
{
    // Limites verticais considerando o raio.
    const double minY = bubble.radius;

    const double maxY =
        BUBBLE_SURFACE_Y - minY;

    // Calcular a nova posicao vertical.
    const double y =
        bubble.y + bubble.speed * seconds;

    // Continuar a subida enquanto a bolha
    // nao atingir a superficie.
    if (y < maxY)
    {
        bubble.y = static_cast<float>(y);
        return;
    }

    // A bolha atingiu a superficie
    // com a bomba desligada.
    if (!bubblesEnabled)
    {
        bubble.active = false;
        return;
    }

    // Bomba ligada.
    // Reciclar a bolha preservando
    // o deslocamento excedente.
    bubble.y = static_cast<float>(
        minY + std::fmod(
            y - minY,
            maxY - minY
        )
    );

    // Gerar uma nova posicao no emissor.
    generateBubblePosition(bubble);
}

void updateBubbles(float deltaTime)
{
    // Ignorar intervalos de tempo invalidos.
    if (deltaTime <= 0.0f)
        return;

    // =====================================
    // MOVIMENTO DAS BOLHAS ACTIVAS
    // =====================================

    for (Bubble &bubble : bubbles)
    {
        // As bolhas existentes continuam
        // a subir mesmo com a bomba desligada.
        if (bubble.active)
        {
            riseBubble(bubble, deltaTime);
        }
    }

    // Se a bomba estiver desligada,
    // impedir novas emissoes.
    if (!bubblesEnabled)
        return;

    // =====================================
    // EMISSAO PROGRESSIVA
    // =====================================

    // Acumular o tempo real decorrido.
    emissionTime += deltaTime;

    for (Bubble &bubble : bubbles)
    {
        // Procurar uma bolha inactiva.
        if (bubble.active)
            continue;

        // Aguardar pelo intervalo de emissao.
        if (emissionTime < BUBBLE_EMISSION_INTERVAL)
            return;

        // Consumir um intervalo de emissao.
        emissionTime -= BUBBLE_EMISSION_INTERVAL;

        // Gerar uma nova posicao no emissor.
        generateBubblePosition(bubble);

        // Posicionar a bolha no fundo.
        bubble.y = bubble.radius;

        // Reactivar a bolha.
        bubble.active = true;

        // Compensar o tempo decorrido
        // desde o instante da emissao.
        riseBubble(bubble, emissionTime);
    }

    // Todas as bolhas estao activas.
    // Evitar acumular emissoes futuras.
    emissionTime = 0.0;
}
