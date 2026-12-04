#include "raylib.h"
#include "rlgl.h"
#include <cmath>

int main()
{
    InitWindow(960, 640, "Hands-on 4 - Transformaciones 3D");
    SetTargetFPS(60);

    Camera3D camera = {0};
    camera.position = (Vector3){0.0f, 8.0f, 14.0f};
    camera.target = (Vector3){0.0f, 1.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float tiempo = 0.0f;

    // Parámetros de Traslación (Cubo izquierdo)
    float centroX = -4.5f;
    float amplitudX = 2.0f;
    float velocidad = 2.0f;
    Vector3 posicionTranslacion = {centroX, 1.0f, 0.0f};

    // Parámetros de Rotación (Cilindro central)
    float anguloRotacion = 0.0f;
    float velocidadAngular = 60.0f; // grados por segundo

    // Parámetros de Escalamiento (Esfera derecha)
    float escalaBase = 1.0f;
    float amplitudEscala = 0.4f;
    float factorEscala = 1.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        tiempo += dt;

        // 1. Cálculo de Traslación en X
        float desplazamientoX = sinf(tiempo * velocidad) * amplitudX;
        posicionTranslacion.x = centroX + desplazamientoX;

        // 2. Cálculo de Rotación (0° a 360°)
        anguloRotacion = fmodf(tiempo * velocidadAngular, 360.0f);

        // 3. Cálculo de Escalamiento uniforme
        factorEscala = escalaBase + sinf(tiempo * velocidad) * amplitudEscala;

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(20, 1.0f);

        // --- FIGURA 1: TRASLACIÓN (Cubo Izquierda - Rojo) ---
        DrawCube(posicionTranslacion, 1.5f, 1.5f, 1.5f, RED);
        DrawCubeWires(posicionTranslacion, 1.5f, 1.5f, 1.5f, MAROON);

        // --- FIGURA 2: ROTACIÓN (Cilindro Centro - Azul) ---
        rlPushMatrix();
        rlTranslatef(0.0f, 1.0f, 0.0f);
        rlRotatef(anguloRotacion, 0.0f, 1.0f, 0.0f);        // Rotación en eje Y
        rlRotatef(anguloRotacion * 0.5f, 1.0f, 0.0f, 0.0f); // Inclinación en X
        DrawCylinder((Vector3){0.0f, -0.75f, 0.0f}, 0.8f, 0.8f, 1.5f, 16, BLUE);
        DrawCylinderWires((Vector3){0.0f, -0.75f, 0.0f}, 0.8f, 0.8f, 1.5f, 16, DARKBLUE);
        rlPopMatrix();

        // --- FIGURA 3: ESCALAMIENTO (Esfera Derecha - Verde) ---
        rlPushMatrix();
        rlTranslatef(4.5f, 1.0f, 0.0f);
        rlScalef(factorEscala, factorEscala, factorEscala);
        DrawSphere((Vector3){0.0f, 0.0f, 0.0f}, 0.9f, GREEN);
        DrawSphereWires((Vector3){0.0f, 0.0f, 0.0f}, 0.9f, 12, 12, DARKGREEN);
        rlPopMatrix();

        EndMode3D();

        // HUD informativo
        DrawText("Hands-on 4: Transformaciones 3D (Camara libre: WASD + Mouse)", 15, 15, 20, DARKGRAY);
        DrawText(TextFormat("1. Traslacion (Rojo): dx = %.2f", desplazamientoX), 15, 45, 18, MAROON);
        DrawText(TextFormat("2. Rotacion (Azul): angulo = %.1f deg", anguloRotacion), 15, 70, 18, DARKBLUE);
        DrawText(TextFormat("3. Escalamiento (Verde): escala = %.2fx", factorEscala), 15, 95, 18, DARKGREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}