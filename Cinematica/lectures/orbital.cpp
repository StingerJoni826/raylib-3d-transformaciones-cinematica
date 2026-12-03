#include <raylib.h>
#include <raymath.h>
#include <cmath>

// Función de Easing: EaseInOutCubic (t debe estar en rango [0.0, 1.0])
float EaseInOutCubic(float t) {
    return (t < 0.5f) ? (4.0f * t * t * t) : (1.0f - powf(-2.0f * t + 2.0f, 3.0f) / 2.0f);
}

// Función de Easing: EaseInOutSine
float EaseInOutSine(float t) {
    return -(cosf(PI * t) - 1.0f) / 2.0f;
}

int main() {
    const int screenWidth = 1200;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Tutorial 2: Cinematica 3D - Movimiento Orbital (fmod + Easing)");

    // Cámara 3D libre
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 12.0f, 16.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float totalTime = 0.0f;
    const float period = 5.0f; // Duración de 1 vuelta completa (5 segundos)
    bool paused = false;

    DisableCursor();
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) paused = !paused;
        if (IsKeyPressed(KEY_R)) totalTime = 0.0f;
        UpdateCamera(&camera, CAMERA_FREE);

        if (!paused) {
            totalTime += GetFrameTime();
        }

        // --- CÁLCULOS DE CINEMÁTICA ORBITAL CON FMOD Y EASING (Snippet) ---
        // 1. Ciclo periódico con fmod normalizado a [0.0, 1.0]
        float cycleTime = fmodf(totalTime, period);
        float t = cycleTime / period;

        // 2. Aplicar Easing al progreso angular y convertir a radianes [0, 2*PI]
        float easedT = EaseInOutCubic(t);
        float theta1 = easedT * 2.0f * PI;

        // 3. Coordenadas orbitales del Planeta 1 (Órbita circular de radio R1 = 4.5)
        float R1 = 4.5f;
        Vector3 posPlanet1 = {
            R1 * cosf(theta1),
            0.5f,
            R1 * sinf(theta1)
        };

        // 4. Coordenadas del Planeta 2 (Órbita elíptica inclinada, periodo doble)
        float t2 = fmodf(totalTime, period * 1.5f) / (period * 1.5f);
        float theta2 = EaseInOutSine(t2) * 2.0f * PI;
        Vector3 posPlanet2 = {
            7.5f * cosf(theta2),          // Semieje mayor a = 7.5
            1.5f * sinf(theta2),          // Inclinación vertical en Y
            5.0f * sinf(theta2)           // Semieje menor b = 5.0
        };

        // 5. Satélite orbitando alrededor del Planeta 1 (Órbita secundaria rápida)
        float tMoon = fmodf(totalTime, 1.25f) / 1.25f;
        float thetaMoon = tMoon * 2.0f * PI;
        float rMoon = 1.3f;
        Vector3 posMoon = {
            posPlanet1.x + rMoon * cosf(thetaMoon),
            posPlanet1.y,
            posPlanet1.z + rMoon * sinf(thetaMoon)
        };
        // ------------------------------------------------------------------

        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode3D(camera);
            DrawGrid(20, 1.0f);

            // Cuerpo central (Estrella)
            DrawSphere((Vector3){0.0f, 0.5f, 0.0f}, 1.2f, GOLD);

            // Trayectoria guía del Planeta 1
            DrawCircle3D((Vector3){0.0f, 0.5f, 0.0f}, R1, (Vector3){1, 0, 0}, 90.0f, Fade(SKYBLUE, 0.4f));

            // Planeta 1 (Esfera)
            DrawSphere(posPlanet1, 0.55f, BLUE);

            // Satélite (Cubo pequeño orbitando al Planeta 1)
            DrawCube(posMoon, 0.35f, 0.35f, 0.35f, ORANGE);
            DrawLine3D(posPlanet1, posMoon, Fade(ORANGE, 0.5f));

            // Planeta 2 (Cubo en órbita elíptica inclinada)
            DrawCube(posPlanet2, 0.8f, 0.8f, 0.8f, GREEN);
            DrawCubeWires(posPlanet2, 0.8f, 0.8f, 0.8f, LIME);

        EndMode3D();

        // Interfaz didáctica en pantalla (HUD)
        DrawRectangle(10, 10, 500, 140, Fade(DARKGRAY, 0.85f));
        DrawText("TUTORIAL 2: CINEMATICA ORBITAL (fmod + Easing)", 20, 20, 18, GOLD);
        DrawText(TextFormat("Tiempo ciclo (fmod): %.2f / %.1f s (t = %.2f)", cycleTime, period, t), 20, 50, 16, WHITE);
        DrawText(TextFormat("Angulo con Easing: %.2f rad (%.0f deg)", theta1, theta1 * RAD2DEG), 20, 75, 16, SKYBLUE);
        DrawText("Azul: Circular + EaseCubic | Verde: Eliptica | Naranja: Satelite", 20, 100, 14, LIGHTGRAY);
        DrawText("[WASD + Mouse] Camara | [ESPACIO] Pausar | [R] Reiniciar", 20, 120, 14, YELLOW);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
