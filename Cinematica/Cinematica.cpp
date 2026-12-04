#include "raylib.h"
#include <cmath>

// ---------- Funciones de easing (t en [0.0, 1.0]) ----------
float EaseInOutQuad(float t)
{
    if (t < 0.5f)
    {
        return 2.0f * t * t;
    }
    float inv = -2.0f * t + 2.0f;
    return 1.0f - (inv * inv) / 2.0f;
}

float EaseInOutCubic(float t)
{
    return (t < 0.5f) ? (4.0f * t * t * t) : (1.0f - powf(-2.0f * t + 2.0f, 3.0f) / 2.0f);
}

float EaseInOutSine(float t)
{
    return -(cosf(PI * t) - 1.0f) / 2.0f;
}

int main()
{
    InitWindow(1100, 700, "Hands-on 4 - Cinematica 3D");
    SetTargetFPS(60);

    Camera3D camera = {0};
    camera.position = (Vector3){0.0f, 14.0f, 24.0f};
    camera.target = (Vector3){0.0f, 1.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float tiempo = 0.0f;

    // Parámetros de Movimiento Lineal (Esfera azul, izquierda)
    float duracionCiclo = 4.0f; // ida + regreso
    Vector3 puntoInicio = {-13.0f, 1.0f, -2.0f};
    Vector3 puntoFin = {-8.0f, 1.0f, 2.0f};
    Vector3 posicionLineal = puntoInicio;

    // Parámetros de Movimiento Oscilatorio (Centro)
    float amplitud = 2.5f;   // A
    float frecuencia = 2.5f; // w (rad/s)

    // Parámetros de Movimiento Orbital (Derecha)
    Vector3 centroOrbita = {11.0f, 1.0f, 0.0f};
    float periodo = 5.0f;     // 1 vuelta del planeta 1
    float R1 = 3.0f;          // radio del planeta 1
    float rLuna = 1.0f;       // radio del satélite
    float periodoLuna = 1.25f;

    DisableCursor(); // Captura el ratón para la cámara libre

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        tiempo += dt;

        // 1. Cálculo de Movimiento Lineal (fmod + easing, ida y vuelta)
        float tiempoCiclo = fmodf(tiempo, duracionCiclo);
        float mitad = duracionCiclo * 0.5f;
        float tLineal = 0.0f;
        if (tiempoCiclo < mitad)
        {
            tLineal = tiempoCiclo / mitad; // 0.0 -> 1.0 (ida)
        }
        else
        {
            tLineal = (duracionCiclo - tiempoCiclo) / mitad; // 1.0 -> 0.0 (regreso)
        }
        float tSuavizado = EaseInOutQuad(tLineal);
        posicionLineal.x = puntoInicio.x + (puntoFin.x - puntoInicio.x) * tSuavizado;
        posicionLineal.y = puntoInicio.y + (puntoFin.y - puntoInicio.y) * tSuavizado;
        posicionLineal.z = puntoInicio.z + (puntoFin.z - puntoInicio.z) * tSuavizado;

        // 2. Cálculo de Movimiento Oscilatorio: x(t) = A * sin(w * t)
        float posX = amplitud * sinf(frecuencia * tiempo);              // cubo, eje X
        float velX = amplitud * frecuencia * cosf(frecuencia * tiempo); // v = A*w*cos(w*t)
        float posZ = 3.0f * sinf(1.5f * tiempo);                        // cilindro, eje Z
        float posY = 3.0f + 2.0f * sinf(2.0f * tiempo);                 // esfera, eje Y
        float posX2 = 2.0f * sinf(3.0f * tiempo + PI / 2.0f);           // cono, eje X con fase

        // 3. Cálculo de Movimiento Orbital (fmod + easing)
        float tOrbita = fmodf(tiempo, periodo) / periodo;
        float theta1 = EaseInOutCubic(tOrbita) * 2.0f * PI;
        Vector3 posPlaneta1 = {
            centroOrbita.x + R1 * cosf(theta1),
            centroOrbita.y,
            centroOrbita.z + R1 * sinf(theta1)};

        float t2 = fmodf(tiempo, periodo * 1.5f) / (periodo * 1.5f);
        float theta2 = EaseInOutSine(t2) * 2.0f * PI;
        Vector3 posPlaneta2 = {
            centroOrbita.x + 5.0f * cosf(theta2), // semieje mayor a = 5.0
            centroOrbita.y + 1.0f * sinf(theta2), // inclinación en Y
            centroOrbita.z + 3.5f * sinf(theta2)};// semieje menor b = 3.5

        float tLuna = fmodf(tiempo, periodoLuna) / periodoLuna;
        float thetaLuna = tLuna * 2.0f * PI;
        Vector3 posLuna = {
            posPlaneta1.x + rLuna * cosf(thetaLuna),
            posPlaneta1.y,
            posPlaneta1.z + rLuna * sinf(thetaLuna)};

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(40, 1.0f);

        // --- FIGURA 1: LINEAL (Esfera Izquierda - Azul) ---
        DrawLine3D(puntoInicio, puntoFin, LIGHTGRAY);
        DrawSphere(puntoInicio, 0.25f, SKYBLUE);
        DrawSphere(puntoFin, 0.25f, DARKBLUE);
        DrawSphere(posicionLineal, 0.75f, BLUE);
        DrawSphereWires(posicionLineal, 0.76f, 10, 10, DARKBLUE);

        // --- FIGURA 2: OSCILATORIO (Centro) ---
        // Cubo en X
        DrawLine3D((Vector3){-amplitud, 1.0f, -5.0f}, (Vector3){amplitud, 1.0f, -5.0f}, GRAY);
        DrawCube((Vector3){posX, 1.0f, -5.0f}, 1.2f, 1.2f, 1.2f, PURPLE);
        DrawCubeWires((Vector3){posX, 1.0f, -5.0f}, 1.2f, 1.2f, 1.2f, DARKPURPLE);
        // Cilindro en Z
        DrawLine3D((Vector3){-4.0f, 0.4f, -3.0f}, (Vector3){-4.0f, 0.4f, 3.0f}, GRAY);
        DrawCylinder((Vector3){-4.0f, 0.4f, posZ}, 0.6f, 0.6f, 1.2f, 8, SKYBLUE);
        DrawCylinderWires((Vector3){-4.0f, 0.4f, posZ}, 0.61f, 0.61f, 1.21f, 8, DARKBLUE);
        // Esfera en Y
        DrawLine3D((Vector3){0.0f, 1.0f, 0.0f}, (Vector3){0.0f, 5.0f, 0.0f}, GRAY);
        DrawSphere((Vector3){0.0f, posY, 0.0f}, 0.7f, LIME);
        DrawSphereWires((Vector3){0.0f, posY, 0.0f}, 0.72f, 12, 12, DARKGREEN);
        // Cono en X, desfasado 90 grados
        DrawLine3D((Vector3){-2.0f, 1.0f, 5.0f}, (Vector3){2.0f, 1.0f, 5.0f}, GRAY);
        DrawCylinder((Vector3){posX2, 0.2f, 5.0f}, 0.0f, 0.7f, 1.4f, 12, ORANGE);
        DrawCylinderWires((Vector3){posX2, 0.2f, 5.0f}, 0.0f, 0.71f, 1.41f, 12, BROWN);

        // --- FIGURA 3: ORBITAL (Derecha) ---
        DrawSphere(centroOrbita, 1.0f, GOLD);                                            // estrella
        DrawCircle3D(centroOrbita, R1, (Vector3){1, 0, 0}, 90.0f, Fade(DARKBLUE, 0.4f)); // guía planeta 1
        DrawSphere(posPlaneta1, 0.5f, MAROON);                                           // planeta 1
        DrawCube(posLuna, 0.3f, 0.3f, 0.3f, BROWN);                                      // satélite
        DrawLine3D(posPlaneta1, posLuna, Fade(BROWN, 0.5f));
        DrawCube(posPlaneta2, 0.7f, 0.7f, 0.7f, DARKGREEN);                              // planeta 2
        DrawCubeWires(posPlaneta2, 0.7f, 0.7f, 0.7f, LIME);

        EndMode3D();

        // HUD informativo
        DrawText("Hands-on 4: Cinematica 3D (Camara libre: WASD + Mouse)", 15, 15, 20, DARKGRAY);
        DrawText(TextFormat("1. Lineal (Azul): t = %.2f  ->  easing = %.2f", tLineal, tSuavizado), 15, 45, 18, DARKBLUE);
        DrawText(TextFormat("2. Oscilatorio (Morado): x = %.2f  v = %.2f  (A=%.1f, w=%.1f)", posX, velX, amplitud, frecuencia), 15, 70, 18, DARKPURPLE);
        DrawText(TextFormat("3. Orbital (Rojo/Verde): ciclo = %.2f / %.1f s  angulo = %.0f deg", tOrbita * periodo, periodo, theta1 * RAD2DEG), 15, 95, 18, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
