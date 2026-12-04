#include "raylib.h"
#include <math.h>

int main(void)
{
    InitWindow(1000, 750, "Cinematica 3D: Movimiento Oscilatorio (Seno)");
    SetTargetFPS(60);

    Camera3D cam = { 0 };
    cam.position = { 0.0f, 10.0f, 22.0f };
    cam.target = { 0.0f, 1.0f, 0.0f };
    cam.up = { 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    float camRadio = 24.0f, camAngulo = 1.57f, camAltura = 10.0f;
    float t = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        t += dt;

        if (IsKeyDown(KEY_LEFT))  camAngulo -= 1.5f * dt;
        if (IsKeyDown(KEY_RIGHT)) camAngulo += 1.5f * dt;
        if (IsKeyDown(KEY_UP))    camRadio = fmaxf(5.0f, camRadio - 12.0f * dt);
        if (IsKeyDown(KEY_DOWN))  camRadio = fminf(50.0f, camRadio + 12.0f * dt);
        if (IsKeyDown(KEY_W))     camAltura += 8.0f * dt;
        if (IsKeyDown(KEY_S))     camAltura = fmaxf(1.0f, camAltura - 8.0f * dt);
        cam.position = { cosf(camAngulo) * camRadio, camAltura, sinf(camAngulo) * camRadio };

        // ---- CALCULOS DE LA CINEMATICA OSCILATORIA ----
        float amplitud = 5.0f, frecuencia = 2.5f;                  // A y w
        float posX = amplitud * sinf(frecuencia * t);              // cubo, eje X
        float velX = amplitud * frecuencia * cosf(frecuencia * t); // v = A*w*cos(w*t)
        float posZ = 4.0f * sinf(1.5f * t);                        // cilindro, eje Z
        float posY = 3.0f + 2.0f * sinf(2.0f * t);                 // esfera, eje Y
        float posX2 = 3.0f * sinf(3.0f * t + PI / 2.0f);           // cono, eje X con fase

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);
        DrawGrid(30, 1.0f);

        // Cubo en X
        DrawLine3D({ -amplitud, 1.0f, -6.0f }, { amplitud, 1.0f, -6.0f }, GRAY);
        DrawCube({ posX, 1.0f, -6.0f }, 1.5f, 1.5f, 1.5f, PURPLE);
        DrawCubeWires({ posX, 1.0f, -6.0f }, 1.5f, 1.5f, 1.5f, DARKPURPLE);

        // Cilindro en Z
        DrawLine3D({ -8.0f, 0.4f, -4.0f }, { -8.0f, 0.4f, 4.0f }, GRAY);
        DrawCylinder({ -8.0f, 0.4f, posZ }, 0.6f, 0.6f, 1.2f, 8, SKYBLUE);
        DrawCylinderWires({ -8.0f, 0.4f, posZ }, 0.61f, 0.61f, 1.21f, 8, DARKBLUE);

        // Esfera en Y
        DrawLine3D({ 8.0f, 1.0f, 0.0f }, { 8.0f, 5.0f, 0.0f }, GRAY);
        DrawSphere({ 8.0f, posY, 0.0f }, 0.7f, LIME);
        DrawSphereWires({ 8.0f, posY, 0.0f }, 0.72f, 12, 12, DARKGREEN);

        // Cono en X, desfasado 90 grados
        DrawLine3D({ -3.0f, 1.0f, 6.0f }, { 3.0f, 1.0f, 6.0f }, GRAY);
        DrawCylinder({ posX2, 0.2f, 6.0f }, 0.0f, 0.7f, 1.4f, 12, ORANGE);
        DrawCylinderWires({ posX2, 0.2f, 6.0f }, 0.0f, 0.71f, 1.41f, 12, MAROON);

        EndMode3D();

        DrawRectangle(10, 10, 620, 100, Fade(SKYBLUE, 0.2f));
        DrawText("Movimiento Oscilatorio 3D: x(t) = A * sin(w * t)", 20, 18, 20, DARKGRAY);
        DrawText(TextFormat("Cubo  x: %.2f   v: %.2f   (A=5.0, w=2.5)", posX, velX), 20, 48, 18, DARKPURPLE);
        DrawText("Flechas / W / S: mover camara", 20, 76, 18, DARKBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
