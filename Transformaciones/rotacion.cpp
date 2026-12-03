#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

int main() {
    const int screenWidth = 1200;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Tutorial 1: Transformaciones 3D - Rotacion");

    // Configuración de Cámara 3D libre
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0f, 8.0f, 14.0f };
    camera.target = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // Creación de mallas y modelos para aplicar transformaciones matriciales
    Mesh cubeMesh = GenMeshCube(2.0f, 2.0f, 2.0f);
    Model cubeModel = LoadModelFromMesh(cubeMesh);

    Mesh cylMesh = GenMeshCylinder(0.8f, 2.5f, 16);
    Model cylModel = LoadModelFromMesh(cylMesh);

    Mesh coneMesh = GenMeshCone(0.8f, 1.8f, 16);
    Model coneModel = LoadModelFromMesh(coneMesh);

    float angle = 0.0f;
    bool paused = false;

    DisableCursor(); // Captura el ratón para mover la cámara libremente
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // Controles de simulación y cámara
        if (IsKeyPressed(KEY_SPACE)) paused = !paused;
        if (IsKeyPressed(KEY_R)) angle = 0.0f;
        UpdateCamera(&camera, CAMERA_FREE);

        float dt = GetFrameTime();
        if (!paused) {
            angle += 60.0f * dt; // Velocidad angular: 60 grados por segundo
            if (angle >= 360.0f) angle -= 360.0f;
        }
        float rad = angle * DEG2RAD;

        // --- CÁLCULOS DE ROTACIÓN (Ideal para el snippet de la infografía) ---
        // 1. Rotación simple en eje Y (Cubo izquierdo)
        cubeModel.transform = MatrixRotateY(rad);

        // 2. Rotación compuesta en 3 ejes X, Y, Z (Cilindro central)
        cylModel.transform = MatrixRotateXYZ((Vector3){ rad, rad * 0.5f, rad * 0.25f });

        // 3. Rotación de orientación local del cono (Derecha)
        coneModel.transform = MatrixRotateX(90.0f * DEG2RAD);
        // ----------------------------------------------------------------------

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
            DrawGrid(20, 1.0f);

            // 1. FIGURA IZQUIERDA: Cubo rotando en su propio origen (Eje Y)
            Vector3 posCube = { -5.0f, 1.5f, 0.0f };
            DrawModel(cubeModel, posCube, 1.0f, BLUE);
            DrawModelWires(cubeModel, posCube, 1.0f, DARKBLUE);
            DrawLine3D((Vector3){-5.0f, 0.0f, 0.0f}, (Vector3){-5.0f, 3.5f, 0.0f}, RED); // Eje de giro Y

            // 2. FIGURA CENTRAL: Cilindro con rotación compuesta (Ejes X, Y, Z)
            Vector3 posCyl = { 0.0f, 2.0f, 0.0f };
            DrawModel(cylModel, posCyl, 1.0f, GREEN);
            DrawModelWires(cylModel, posCyl, 1.0f, DARKGREEN);

            // 3. FIGURA DERECHA: Cono rotando alrededor de un pivote externo (radio = 2.0)
            Vector3 pivot = { 5.0f, 1.5f, 0.0f };
            DrawSphere(pivot, 0.2f, RED); // Marca visual del pivote

            rlPushMatrix();
                rlTranslatef(pivot.x, pivot.y, pivot.z); // Paso 1: Ir al pivote
                rlRotatef(angle, 0.0f, 1.0f, 0.0f);      // Paso 2: Rotar ángulo
                rlTranslatef(2.0f, 0.0f, 0.0f);          // Paso 3: Desplazar al radio
                DrawModel(coneModel, (Vector3){0, 0, 0}, 1.0f, ORANGE);
                DrawModelWires(coneModel, (Vector3){0, 0, 0}, 1.0f, MAROON);
            rlPopMatrix();

        EndMode3D();

        // Interfaz didáctica en pantalla (HUD)
        DrawRectangle(10, 10, 460, 135, Fade(LIGHTGRAY, 0.85f));
        DrawText("TUTORIAL 1: ROTACION 3D", 20, 20, 20, DARKBLUE);
        DrawText(TextFormat("Angulo actual: %.1f deg (%.2f rad)", angle, rad), 20, 50, 18, BLACK);
        DrawText("Izq: Eje Y | Centro: Rotacion XYZ | Der: Pivote Externo", 20, 75, 15, DARKGRAY);
        DrawText("[WASD + Mouse] Mover Camara | [ESPACIO] Pausar | [R] Reiniciar", 20, 105, 14, MAROON);

        EndDrawing();
    }

    UnloadModel(cubeModel);
    UnloadModel(cylModel);
    UnloadModel(coneModel);
    CloseWindow();
    return 0;
}
