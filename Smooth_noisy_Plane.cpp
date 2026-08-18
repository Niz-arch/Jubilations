#include <vector>
#include <cmath>
#include <raylib.h>
#include "FastNoiseLite.h"

const int GRID_SIZE = 40;
const float NOISE_FREQUENCY = 0.08f;
const float SPACING = 1.0f;

class Trigone{
    public:
        Vector3* p1;
        Vector3* p2;
        Vector3* p3;

        Trigone(Vector3* p1_in, Vector3* p2_in, Vector3* p3_in): p1(p1_in), p2(p2_in), p3(p3_in){}
        void Draw(){
            DrawTriangle3D(*p1, *p2, *p3, GRAY);
            DrawLine3D(*p1, *p2, BLACK);
            DrawLine3D(*p1, *p3, BLACK);
            DrawLine3D(*p2, *p3, BLACK);
        }
};

class Grid{
    public:
        std::vector<std::vector<Vector3>> positions;
        std::vector<Trigone*> trigons;
        float random_variable = 0;

        Grid(){
            positions.resize(GRID_SIZE, std::vector<Vector3>(GRID_SIZE));
            for (int i = 0; i < GRID_SIZE; i++){
                for (int j = 0; j < GRID_SIZE; j++){
                    positions[i][j] = {(float)i * SPACING, 0, (float)j * SPACING};
                }
            }

            for (int row = 0; row < GRID_SIZE - 1; row++){
                for (int col = 0; col < GRID_SIZE - 1; col++){
                    Vector3* topLeft     = &positions[row][col];
                    Vector3* topRight    = &positions[row][col + 1];
                    Vector3* bottomLeft  = &positions[row + 1][col];
                    Vector3* bottomRight = &positions[row + 1][col + 1];

                    trigons.push_back(new Trigone(topLeft, topRight, bottomRight));
                    trigons.push_back(new Trigone(topLeft, bottomRight, bottomLeft));
                }
            }
        }

        void Draw(){
            for (Trigone* t : trigons){
                t->Draw();
            }
        }

        void Update(){
            random_variable += 0.02f;

            FastNoiseLite noise;
            noise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
            noise.SetFrequency(NOISE_FREQUENCY);

            for (int i = 0; i < GRID_SIZE; i++){
                for (int j = 0; j < GRID_SIZE; j++){
                    float nx = (float)i + random_variable;
                    float ny = (float)j + random_variable;
                    positions[i][j].y = noise.GetNoise(nx, ny) * 3.0f;
                }
            }
        }
};

int main(){
    const int screen_width{800}, screen_height{800};

    InitWindow(screen_width, screen_height, "3D terrain");

    Vector3 target = {(float)GRID_SIZE / 2.0f, 0, (float)GRID_SIZE / 2.0f};
    float camDistance = (float)GRID_SIZE * 1.6f;
    float camYaw = 45.0f * DEG2RAD;
    float camPitch = 35.0f * DEG2RAD;

    Camera3D camera;
    camera.target = target;
    camera.up = {0, 1, 0};
    camera.fovy = 45;
    camera.projection = CAMERA_PERSPECTIVE;

    Grid gridy;

    while (!WindowShouldClose()){
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            Vector2 delta = GetMouseDelta();
            camYaw   -= delta.x * 0.005f;
            camPitch -= delta.y * 0.005f;

            const float pitchLimit = 89.0f * DEG2RAD;
            if (camPitch > pitchLimit) camPitch = pitchLimit;
            if (camPitch < -pitchLimit) camPitch = -pitchLimit;
        }

        camDistance -= GetMouseWheelMove() * 2.0f;
        if (camDistance < 5.0f) camDistance = 5.0f;
        if (camDistance > (float)GRID_SIZE * 4.0f) camDistance = (float)GRID_SIZE * 4.0f;

        camera.position.x = target.x + camDistance * cosf(camPitch) * sinf(camYaw);
        camera.position.y = target.y + camDistance * sinf(camPitch);
        camera.position.z = target.z + camDistance * cosf(camPitch) * cosf(camYaw);

        BeginDrawing();
        gridy.Update();
        ClearBackground(WHITE);
        BeginMode3D(camera);
        // DrawGrid(GRID_SIZE*10, SPACING);
        gridy.Draw();
        EndMode3D();
        EndDrawing();
    }

    CloseWindow();
}
