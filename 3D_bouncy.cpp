#include "MyFunctions.h"
#include "raylib.h"
#include <raymath.h>
#include <cmath>

constexpr int screen_width{800}, screen_height{800};
constexpr int GRID = 20;
constexpr int SPACING = 1;
constexpr float BOX_SIZE = 10;
constexpr float ECART = 0.3;
constexpr int FPS = 165;

// classes
class Ball3D{
    public:
        // attributes
        Vector3 center;
        float radius;
        Color color;
        float elasticity;
        float accelaration = -0.0981;
        float reaction;
        Vector3 speed;
        // functions
        Ball3D(Vector3 cen, float rad, Color col, float elas): center(cen), radius(rad), color(col), elasticity(elas){
            reaction = 0;
            speed = {0,0,0};
        }
        void Draw(){
            DrawSphere(center, radius, color);
        }

        void Update(){
            speed.y += accelaration / FPS;
            center = Vector3Add(center, speed);

            if (center.y <= radius){
                center.y = radius;
                speed.y = -speed.y * elasticity;
            }
        }
};

// declarations
void CreateBox();
void UpdateOrbitCamera(Camera3D &camera, Vector3 target, float &yaw, float &pitch, float &distance);

int main(){
    InitWindow(screen_width, screen_height, "3D terrain");
    SetTargetFPS(FPS);

    Vector3 target = {5, 5, 5};
    Camera3D camera = {0};
    camera.target = target;
    camera.up = {0, 1, 0};
    camera.fovy = 50;
    camera.projection = CAMERA_PERSPECTIVE;

    float camYaw = 45.0f * DEG2RAD;
    float camPitch = 30.0f * DEG2RAD;
    float camDistance = GRID;

    Ball3D red_ball({2, 6, 2}, 0.5, RED, 0);

    while (!WindowShouldClose()){
        UpdateOrbitCamera(camera, target, camYaw, camPitch, camDistance);

        BeginDrawing();
        ClearBackground(WHITE);
        BeginMode3D(camera);
        red_ball.Update();
        CreateBox();
        red_ball.Draw();
        EndMode3D();
        EndDrawing();
    }
    CloseWindow();
}


void UpdateOrbitCamera(Camera3D &camera, Vector3 target, float &yaw, float &pitch, float &distance){
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
        Vector2 delta = GetMouseDelta();
        yaw   -= delta.x * 0.005f;
        pitch -= delta.y * 0.005f;

        const float pitchLimit = 89.0f * DEG2RAD;
        if (pitch > pitchLimit) pitch = pitchLimit;
        if (pitch < -pitchLimit) pitch = -pitchLimit;
    }

    distance -= GetMouseWheelMove() * 1.0f;
    if (distance < 2.0f) distance = 2.0f;
    if (distance > 60.0f) distance = 60.0f;

    camera.position.x = target.x + distance * cosf(pitch) * sinf(yaw);
    camera.position.y = target.y + distance * sinf(pitch);
    camera.position.z = target.z + distance * cosf(pitch) * cosf(yaw);
}

void CreateBox(){
    DrawRectangle3D({5, -0.01, 5}, BOX_SIZE, BOX_SIZE, 0, 0, BLACK);
    DrawRectangle3D({5, 0, 5}, BOX_SIZE - ECART, BOX_SIZE - ECART, 0, 0, GRAY);
    DrawRectangle3D({-0.01, 5, 5}, BOX_SIZE, BOX_SIZE, 90, 90, BLACK);
    DrawRectangle3D({0, 5, 5}, BOX_SIZE - ECART, BOX_SIZE - ECART, 90, 90, GRAY);
    DrawRectangle3D({5, 5, -0.01}, BOX_SIZE, BOX_SIZE, 0, 90, BLACK);
    DrawRectangle3D({5, 5, 0}, BOX_SIZE - ECART, BOX_SIZE - ECART, 0, 90, GRAY);
}
