#include "raylib.h"
#include "rlgl.h"
#include <math.h>

// ---------- Estrella----------
void DrawStar3D(Color fillColor, Color wireColor)
{
    DrawSphere({ 0.0f, 0.0f, 0.0f }, 0.65f, fillColor);
    DrawSphereWires({ 0.0f, 0.0f, 0.0f }, 0.65f, 10, 10, wireColor);

    for (int i = 0; i < 5; i++)
    {
        float angleDeg = i * 72.0f;

        rlPushMatrix();
            rlRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
            rlTranslatef(0.0f, 1.15f, 0.0f);
            DrawCylinder({ 0.0f, -0.55f, 0.0f }, 0.05f, 0.48f, 1.1f, 10, fillColor);
            DrawCylinderWires({ 0.0f, -0.55f, 0.0f }, 0.05f, 0.48f, 1.1f, 10, wireColor);
        rlPopMatrix();
    }
}

// ---------- Cilindro----------
void DrawCylinder3D(Color fillColor, Color wireColor)
{
    // La base se dibuja en y = -0.8 y la altura es 1.6, así queda centrado
    DrawCylinder({ 0.0f, -0.8f, 0.0f }, 0.7f, 0.7f, 1.6f, 16, fillColor);
    DrawCylinderWires({ 0.0f, -0.8f, 0.0f }, 0.7f, 0.7f, 1.6f, 16, wireColor);
}

// ---------- Cubo----------
void DrawCube3D(Color fillColor, Color wireColor)
{
    DrawCube({ 0.0f, 0.0f, 0.0f }, 1.5f, 1.5f, 1.5f, fillColor);
    DrawCubeWires({ 0.0f, 0.0f, 0.0f }, 1.5f, 1.5f, 1.5f, wireColor);
}

// Texto bajo cada figura
void Label(const char* text, int centerX)
{
    DrawText(text, centerX - MeasureText(text, 20) / 2, 500, 20, DARKGRAY);
}

int main(void)
{
    InitWindow(800, 600, "Rotacion Oscilante 3D - Cilindro, Cubo y Estrella");
    SetTargetFPS(60);

    Camera3D cam = { 0 };
    cam.position = { 0.0f, 3.5f, 11.0f };
    cam.target = { 0.0f, 0.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        // Oscilación armónica suave entre -45° y +45°
        float angulo = sinf(GetTime() * 2.0f) * 45.0f;

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);

        // Cilindro: rotación oscilante sobre el eje X (izquierda)
        rlPushMatrix();
            rlTranslatef(-3.5f, 0.0f, 0.0f);
            rlRotatef(angulo, 1.0f, 0.0f, 0.0f);
            DrawCylinder3D(GREEN, DARKGREEN);
        rlPopMatrix();

        // Cubo: rotación oscilante sobre el eje Y (centro)
        rlPushMatrix();
            rlTranslatef(0.0f, 0.0f, 0.0f);
            rlRotatef(angulo, 0.0f, 1.0f, 0.0f);
            DrawCube3D(GOLD, ORANGE);
        rlPopMatrix();

        // Estrella: rotación oscilante sobre el eje Z (derecha)
        rlPushMatrix();
            rlTranslatef(3.5f, 0.0f, 0.0f);
            rlRotatef(angulo, 0.0f, 0.0f, 1.0f);
            DrawStar3D(PINK, MAROON);
        rlPopMatrix();

        EndMode3D();

        Label("Cilindro - Eje X", 145);
        Label("Cubo - Eje Y", 400);
        Label("Estrella - Eje Z", 655);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

