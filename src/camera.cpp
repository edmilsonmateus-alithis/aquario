#include <GL/freeglut.h>
#include <cmath>
#include "camera.h"
#include "config.h"

struct Vector3
{
    double x;
    double y;
    double z;
};

// Representacao esferica da posicao da camara
struct Orbit
{
    // Angulo horizontal em radianos
    double azimuth;

    // Angulo vertical em radianos
    double elevation;

    // Distancia ao centro do aquario
    double distance;
};

static Vector3 add(Vector3 a, Vector3 b)
{
    return {
        a.x + b.x,
        a.y + b.y,
        a.z + b.z
    };
}

static Vector3 multiply(Vector3 v, double scalar)
{
    return {
        v.x * scalar,
        v.y * scalar,
        v.z * scalar
    };
}

static double dot(Vector3 a, Vector3 b)
{
    return a.x * b.x
         + a.y * b.y
         + a.z * b.z;
}

static Vector3 cross(Vector3 a, Vector3 b)
{
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

static double magnitude(Vector3 v)
{
    return std::sqrt(dot(v, v));
}

static Vector3 normalize(Vector3 v)
{
    double length = magnitude(v);

    // Evitar uma divisao por zero.
    if (length < 1e-10)
        return {0.0, 0.0, 0.0};

    return multiply(v, 1.0 / length);
}

static double clampValue(double value,
                         double minimum,
                         double maximum)
{
    if (value < minimum)
        return minimum;

    if (value > maximum)
        return maximum;

    return value;
}

static double toRadians(double degrees)
{
    return degrees * PI / 180.0;
}

static Vector3 projectToTrackball(int x, int y,
                                  int width,
                                  int height)
{
    // Utilizar a menor dimensao da janela.
    double size = width < height
                ? width
                : height;

    // Raio virtual ajustado a sensibilidade.
    double radius =
        size / (
            600.0 *
            toRadians(CAMERA_SENSITIVITY)
        );

    // Converter as coordenadas do rato.
    // A origem passa a ser o centro da janela.
    double nx = (x - width * 0.5) / radius;
    double ny = (height * 0.5 - y) / radius;

    // Distancia quadratica ao centro.
    double distanceSquared =
        nx * nx + ny * ny;

    double nz;

    // Projectar sobre a superficie da esfera.
    if (distanceSquared <= 0.5)
    {
        nz = std::sqrt(
            1.0 - distanceSquared
        );
    }
    else
    {
        // Extensao hiperbolica para suavizar
        // o movimento nas extremidades.
        nz = 0.5 / std::sqrt(
            distanceSquared
        );
    }

    return normalize({nx, ny, nz});
}

static Vector3 rotateVector(Vector3 v,
                            Vector3 axis,
                            double sinAngle,
                            double cosAngle)
{
    // Primeira componente da formula.
    Vector3 term1 =
        multiply(v, cosAngle);

    // Segunda componente.
    Vector3 term2 =
        multiply(
            cross(axis, v),
            sinAngle
        );

    // Terceira componente.
    Vector3 term3 =
        multiply(
            axis,
            dot(axis, v) *
            (1.0 - cosAngle)
        );

    // Somar as tres componentes.
    return add(
        add(term1, term2),
        term3
    );
}

// Centro geometrico do aquario.
static const Vector3 cameraCenter =
{
    CAMERA_CENTER_X,
    CAMERA_CENTER_Y,
    CAMERA_CENTER_Z
};

// Eixo vertical do mundo.
static const Vector3 worldUp =
{
    0.0,
    1.0,
    0.0
};

// Vector entre o centro e a posicao inicial.
static const Vector3 initialOffset =
{
    CAMERA_INITIAL_X - CAMERA_CENTER_X,
    CAMERA_INITIAL_Y - CAMERA_CENTER_Y,
    CAMERA_INITIAL_Z - CAMERA_CENTER_Z
};

// Distancia actual da camara.
static double cameraDistance =
    magnitude(initialOffset);

// Distancia pretendida da camara.
static double targetDistance =
    cameraDistance;

// Direccao do centro para a camara.
static Vector3 cameraDirection =
    normalize(initialOffset);

// Vector vertical local da camara.
static Vector3 cameraUp =
    normalize(
        cross(
            cameraDirection,
            cross(worldUp, cameraDirection)
        )
    );

// Estado do rato.
static bool isDragging = false;

static int lastMouseX = 0;
static int lastMouseY = 0;

// Perspectivas predefinidas da camara
static const Vector3 views[] =
{
    // 0 - Perspectiva padrao
    {
        CAMERA_INITIAL_X,
        CAMERA_INITIAL_Y,
        CAMERA_INITIAL_Z
    },

    // 1 - Perspectiva frontal
    {
        0.0,
        3.0,
        14.0
    },

    // 2 - Perspectiva lateral esquerda
    {
        -16.0,
          5.0,
          0.0
    },

    // 3 - Perspectiva lateral direita
    {
        16.0,
         5.0,
         0.0
    },

    // 4 - Perspectiva superior inclinada
    {
         0.0,
        18.0,
         4.0
    }
};

// Calcular automaticamente o numero
// de perspectivas disponiveis
static const int VIEW_COUNT =
    sizeof(views) / sizeof(views[0]);

// Indice da perspectiva seleccionada
static int viewIndex = 0;

// Indicar se existe uma transicao activa
static bool transitioning = false;

// Tempo decorrido desde o inicio da transicao
static double elapsed = 0.0;

// Orbita inicial da transicao
static Orbit fromView;

// Orbita de destino
static Orbit toView;

static void rotateCamera(Vector3 previous,
                         Vector3 current)
{
    // Calcular o eixo de rotacao local.
    Vector3 localAxis =
        cross(previous, current);

    // Calcular o seno do angulo.
    double sinAngle =
        magnitude(localAxis);

    // Ignorar movimentos insignificantes.
    if (sinAngle < 1e-10)
        return;

    // Calcular o cosseno do angulo.
    double cosAngle = clampValue(
        dot(previous, current),
        -1.0,
        1.0
    );

    // Determinar o eixo horizontal da camara.
    Vector3 cameraRight = normalize(
        cross(cameraUp, cameraDirection)
    );

    // Converter o eixo local para
    // coordenadas do mundo.
    Vector3 axis = normalize(
        add(
            add(
                multiply(cameraRight, localAxis.x),
                multiply(cameraUp, localAxis.y)
            ),
            multiply(cameraDirection, localAxis.z)
        )
    );

    // Aplicar a rotacao de Rodrigues.
    Vector3 newDirection = rotateVector(
        cameraDirection,
        axis,
        sinAngle,
        cosAngle
    );

    // Calcular o azimute.
    double azimuth = std::atan2(
        newDirection.x,
        newDirection.z
    );

    // Calcular a elevacao.
    double elevation = std::asin(
        clampValue(
            newDirection.y,
            -1.0,
            1.0
        )
    );

    // Limitar o movimento horizontal
    // ao semicirculo frontal.
    azimuth = clampValue(
        azimuth,
        toRadians(CAMERA_MIN_AZIMUTH),
        toRadians(CAMERA_MAX_AZIMUTH)
    );

    // Limitar o movimento vertical.
    elevation = clampValue(
        elevation,
        toRadians(CAMERA_MIN_ELEVATION),
        toRadians(CAMERA_MAX_ELEVATION)
    );

    // Reconstruir a direccao da camara.
    cameraDirection.x =
        std::cos(elevation) *
        std::sin(azimuth);

    cameraDirection.y =
        std::sin(elevation);

    cameraDirection.z =
        std::cos(elevation) *
        std::cos(azimuth);

    // Determinar a orientacao vertical.
    Vector3 referenceUp;

    if (CAMERA_LOCK_HORIZON)
    {
        referenceUp = worldUp;
    }
    else
    {
        referenceUp = rotateVector(
            cameraUp,
            axis,
            sinAngle,
            cosAngle
        );
    }

    // Reconstruir os eixos da camara.
    Vector3 right = cross(
        referenceUp,
        cameraDirection
    );

    // Evitar vectores degenerados.
    if (dot(right, right) < 1e-12)
    {
        right = cross(
            worldUp,
            cameraDirection
        );
    }

    cameraUp = normalize(
        cross(cameraDirection, right)
    );
}

static Orbit getOrbit(Vector3 offset)
{
    // Distancia projectada sobre o plano XZ
    double horizontal = std::hypot(
        offset.x,
        offset.z
    );

    return {
        // Azimute
        std::atan2(
            offset.x,
            offset.z
        ),

        // Elevacao
        std::atan2(
            offset.y,
            horizontal
        ),

        // Distancia ao centro
        magnitude(offset)
    };
}

static void selectView(int index)
{
    // Guardar a perspectiva seleccionada
    viewIndex = index;

    // Obter a posicao de destino
    const Vector3 &eye = views[index];

    // Obter a orbita actual da camara
    // Permite iniciar uma nova transicao
    // mesmo durante outra transicao
    fromView = getOrbit(
        multiply(
            cameraDirection,
            cameraDistance
        )
    );

    // Converter a posicao de destino
    // para coordenadas relativas ao centro
    toView = getOrbit({
        eye.x - cameraCenter.x,
        eye.y - cameraCenter.y,
        eye.z - cameraCenter.z
    });

    // Reiniciar a contagem do tempo
    elapsed = 0.0;

    // Activar a transicao automatica
    transitioning = true;

    // Terminar um eventual arrastamento
    isDragging = false;

    // Sincronizar o destino do zoom
    targetDistance = toView.distance;
}

void nextCameraView()
{
    // Avancar circularmente para
    // a perspectiva seguinte
    selectView(
        (viewIndex + 1) % VIEW_COUNT
    );
}

static void cancelTransition()
{
    // Ignorar se a camara ja estiver
    // em controlo manual
    if (!transitioning)
        return;

    // Interromper o movimento automatico
    transitioning = false;

    // Manter a distancia actual
    // para evitar saltos no zoom
    targetDistance = cameraDistance;
}

static double interpolate(double a,
                          double b,
                          double t)
{
    // Interpolacao linear entre dois valores
    return a + (b - a) * t;
}

void applyCamera()
{
    // Calcular a posicao actual do observador.
    Vector3 eye = add(
        cameraCenter,
        multiply(
            cameraDirection,
            cameraDistance
        )
    );

    // Aplicar a matriz de visualizacao.
    gluLookAt(
        eye.x,
        eye.y,
        eye.z,

        cameraCenter.x,
        cameraCenter.y,
        cameraCenter.z,

        cameraUp.x,
        cameraUp.y,
        cameraUp.z
    );
}

void mouseButton(int button, int state,
                 int x, int y)
{
    // =====================================
    // BOTAO DIREITO
    // =====================================

    // Restaurar a perspectiva padrao
    if (button == GLUT_RIGHT_BUTTON &&
        state == GLUT_DOWN)
    {
        selectView(0);

        return;
    }

    // =====================================
    // BOTAO ESQUERDO
    // =====================================

    // Ignorar os restantes botoes
    if (button != GLUT_LEFT_BUTTON)
        return;

    // Iniciar ou terminar o arrastamento
    isDragging = (state == GLUT_DOWN);

    if (isDragging)
    {
        // Dar prioridade ao controlo manual
        cancelTransition();

        // Guardar a posicao inicial do rato
        lastMouseX = x;
        lastMouseY = y;
    }
}

void mouseMotion(int x, int y)
{
    // Ignorar movimentos sem arrastamento.
    if (!isDragging)
        return;

    // Obter as dimensoes actuais da janela.
    int width = glutGet(GLUT_WINDOW_WIDTH);
    int height = glutGet(GLUT_WINDOW_HEIGHT);

    // Evitar dimensoes invalidas.
    if (width <= 0 || height <= 0)
        return;

    // Projectar a posicao anterior.
    Vector3 previous = projectToTrackball(
        lastMouseX,
        lastMouseY,
        width,
        height
    );

    // Projectar a nova posicao.
    Vector3 current = projectToTrackball(
        x,
        y,
        width,
        height
    );

    // Actualizar a orientacao da camara.
    rotateCamera(previous, current);

    // Guardar a nova referencia.
    lastMouseX = x;
    lastMouseY = y;

    // Solicitar uma nova renderizacao.
    glutPostRedisplay();
}

void mouseWheel(int wheel, int direction,
                int x, int y)
{
    (void)x;
    (void)y;

    // Considerar apenas a roda principal
    if (wheel != 0 || direction == 0)
        return;

    // Interromper uma eventual transicao
    cancelTransition();

    if (direction > 0)
    {
        // Aproximar a camara
        targetDistance /= CAMERA_ZOOM_FACTOR;
    }
    else
    {
        // Afastar a camara
        targetDistance *= CAMERA_ZOOM_FACTOR;
    }

    // Respeitar os limites do zoom
    targetDistance = clampValue(
        targetDistance,
        CAMERA_MIN_DISTANCE,
        CAMERA_MAX_DISTANCE
    );
}

void updateCamera(float deltaTime)
{
    // Ignorar intervalos de tempo invalidos
    if (deltaTime <= 0.0f)
        return;

    // =====================================
    // TRANSICAO ENTRE PERSPECTIVAS
    // =====================================

    if (transitioning)
    {
        // Acumular o tempo decorrido
        elapsed += deltaTime;

        // Calcular o progresso da transicao
        // entre 0 e 1
        double t = clampValue(
            elapsed / CAMERA_TRANSITION_DURATION,
            0.0,
            1.0
        );

        // Aplicar a funcao Smoothstep
        // para suavizar a aceleracao
        // e a desaceleracao
        double s = t * t * (3.0 - 2.0 * t);

        // Interpolar o azimute
        double azimuth = interpolate(
            fromView.azimuth,
            toView.azimuth,
            s
        );

        // Interpolar a elevacao
        double elevation = interpolate(
            fromView.elevation,
            toView.elevation,
            s
        );

        // Interpolar a distancia
        cameraDistance = interpolate(
            fromView.distance,
            toView.distance,
            s
        );

        // Reconstruir a direccao da camara
        cameraDirection.x =
            std::cos(elevation) *
            std::sin(azimuth);

        cameraDirection.y =
            std::sin(elevation);

        cameraDirection.z =
            std::cos(elevation) *
            std::cos(azimuth);

        // Reconstruir o eixo horizontal
        Vector3 right = cross(
            worldUp,
            cameraDirection
        );

        // Manter o horizonte nivelado
        cameraUp = normalize(
            cross(cameraDirection, right)
        );

        // Verificar se a transicao terminou
        if (t >= 1.0)
        {
            transitioning = false;

            // Garantir a distancia final exacta
            cameraDistance = targetDistance;
        }

        // Evitar aplicar simultaneamente
        // o zoom manual
        return;
    }

    // =====================================
    // ZOOM SUAVE
    // =====================================

    // Calcular o factor de suavizacao
    double factor = 1.0 - std::exp(
        -CAMERA_ZOOM_SMOOTHNESS * deltaTime
    );

    // Aproximar progressivamente a distancia
    // actual da distancia pretendida
    cameraDistance +=
        (targetDistance - cameraDistance)
        * factor;

    // Evitar pequenas diferencas residuais
    if (std::abs(
        targetDistance - cameraDistance
    ) < 0.001)
    {
        cameraDistance = targetDistance;
    }
}

void reshape(int width, int height)
{
    if (height == 0)
        height = 1;

    float aspect =
        static_cast<float>(width) / height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, aspect, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}
