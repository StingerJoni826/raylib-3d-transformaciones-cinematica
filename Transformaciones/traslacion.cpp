#include "raylib.h"
#include <cmath>

int main()
{
    InitWindow(960, 640, "Hands-on 4 - Traslacion 3D");
    SetTargetFPS(60);

    Camera3D camera = {0};
    camera.position = (Vector3){0.0f, 6.0f, 10.0f};
    camera.target = (Vector3){0.0f, 1.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float tiempo = 0.0f;

    // Parámetros de Traslación (Cubo - Rojo)
    float centroX = 0.0f;
    float amplitudX = 2.0f;
    float velocidad = 2.0f;
    Vector3 posicionTranslacion = {centroX, 1.0f, 0.0f};

    DisableCursor(); // Captura el ratón para la cámara libre

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        tiempo += dt;

        // 1. Cálculo de Traslación en X
        float desplazamientoX = sinf(tiempo * velocidad) * amplitudX;
        posicionTranslacion.x = centroX + desplazamientoX;

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(20, 1.0f);

        // Recorrido de la traslación (de centroX - A a centroX + A)
        DrawLine3D((Vector3){centroX - amplitudX, 0.05f, 0.0f}, (Vector3){centroX + amplitudX, 0.05f, 0.0f}, GRAY);

        // --- FIGURA: TRASLACIÓN (Cubo - Rojo) ---
        DrawCube(posicionTranslacion, 1.5f, 1.5f, 1.5f, RED);
        DrawCubeWires(posicionTranslacion, 1.5f, 1.5f, 1.5f, MAROON);

        EndMode3D();

        // HUD informativo
        DrawText("Hands-on 4: Traslacion 3D (Camara libre: WASD + Mouse)", 15, 15, 20, DARKGRAY);
        DrawText(TextFormat("Traslacion (Rojo): dx = %.2f   x = %.2f", desplazamientoX, posicionTranslacion.x), 15, 45, 18, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
