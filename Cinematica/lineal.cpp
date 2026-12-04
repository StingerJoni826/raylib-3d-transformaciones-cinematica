#include "raylib.h"
#include <cmath>

// Funcion de easing (suavizado entrada y salida) para t en [0.0, 1.0]
float EaseInOutQuad(float t)
{
    if (t < 0.5f)
    {
        return 2.0f * t * t;
    }
    float inv = -2.0f * t + 2.0f;
    return 1.0f - (inv * inv) / 2.0f;
}

int main()
{
    InitWindow(960, 640, "Hands-on 4 - Cinematica 3D");
    SetTargetFPS(60);

    Camera3D camera = {0};
    camera.position = (Vector3){0.0f, 8.0f, 14.0f};
    camera.target = (Vector3){0.0f, 1.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float tiempo = 0.0f;
    float duracionCiclo = 4.0f;
    Vector3 puntoInicio = {-7.0f, 1.0f, -2.0f};
    Vector3 puntoFin = {-2.0f, 1.0f, 2.0f};
    Vector3 posicionLineal = puntoInicio;

    while (!WindowShouldClose())
    {
        // --- CALCULO DE MOVIMIENTO LINEAL CON FMOD Y EASING (ida y vuelta) ---
        tiempo += GetFrameTime();
        float tiempoCiclo = fmod(tiempo, duracionCiclo);
        float mitad = duracionCiclo * 0.5f;

        float t = 0.0f;
        if (tiempoCiclo < mitad)
        {
            t = tiempoCiclo / mitad; // 0.0 -> 1.0 (ida)
        }
        else
        {
            t = (duracionCiclo - tiempoCiclo) / mitad; // 1.0 -> 0.0 (regreso)
        }

        float tSuavizado = EaseInOutQuad(t);
        posicionLineal.x = puntoInicio.x + (puntoFin.x - puntoInicio.x) * tSuavizado;
        posicionLineal.y = puntoInicio.y + (puntoFin.y - puntoInicio.y) * tSuavizado;
        posicionLineal.z = puntoInicio.z + (puntoFin.z - puntoInicio.z) * tSuavizado;
        // ----------------------------------------------------------------------

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(20, 1.0f);
        DrawLine3D(puntoInicio, puntoFin, LIGHTGRAY);
        DrawSphere(puntoInicio, 0.25f, SKYBLUE);
        DrawSphere(puntoFin, 0.25f, DARKBLUE);
        DrawSphere(posicionLineal, 0.75f, BLUE);
        EndMode3D();

        DrawText("Movimiento lineal (fmod + easing) - Mueve camara con mouse/teclas", 15, 15, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}