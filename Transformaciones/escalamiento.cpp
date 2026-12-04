#include "raylib.h"
#include "rlgl.h"
#include <cmath>

int main()
{
    InitWindow(960, 640, "Hands-on 4 - Escalamiento 3D");
    SetTargetFPS(60);

    Camera3D camera = {0};
    camera.position = (Vector3){0.0f, 6.0f, 10.0f};
    camera.target = (Vector3){0.0f, 1.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float tiempo = 0.0f;

    // Parámetros de Escalamiento (Esfera - Verde)
    float velocidad = 2.0f;
    float escalaBase = 1.0f;
    float amplitudEscala = 0.4f;
    float factorEscala = 1.0f;

    DisableCursor(); // Captura el ratón para la cámara libre

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        tiempo += dt;

        // 1. Cálculo de Escalamiento uniforme
        factorEscala = escalaBase + sinf(tiempo * velocidad) * amplitudEscala;

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(20, 1.0f);

        // Referencia: tamaño original (escala 1.0)
        DrawSphereWires((Vector3){0.0f, 1.0f, 0.0f}, 0.9f, 12, 12, Fade(GRAY, 0.4f));

        // --- FIGURA: ESCALAMIENTO (Esfera - Verde) ---
        rlPushMatrix();
        rlTranslatef(0.0f, 1.0f, 0.0f);
        rlScalef(factorEscala, factorEscala, factorEscala);
        DrawSphere((Vector3){0.0f, 0.0f, 0.0f}, 0.9f, GREEN);
        DrawSphereWires((Vector3){0.0f, 0.0f, 0.0f}, 0.9f, 12, 12, DARKGREEN);
        rlPopMatrix();

        EndMode3D();

        // HUD informativo
        DrawText("Hands-on 4: Escalamiento 3D (Camara libre: WASD + Mouse)", 15, 15, 20, DARKGRAY);
        DrawText(TextFormat("Escalamiento (Verde): escala = %.2fx", factorEscala), 15, 45, 18, DARKGREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
