#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include "MyFunctions.h"


constexpr int screen_width = 800;
constexpr int screen_height = 800;
constexpr int ARENA_RADIUS = 350;

class Arena{
    public:
        float x, y;
        float radius;
        Color color;
        Arena(float radius_in): radius(radius_in){
            x = screen_width/2.0;
            y = screen_height/2.0;
            color = WHITE;
        }
        void Draw(){
            DrawRing({x, y}, radius, radius + 10, 0.0f, 360.0f, 0, color);
        }
};

class Ball{
    public:
        float x,y;
        float radius;
        Color color;
        float speed;
        float vX, vY;
        Ball(float x_in, float y_in, float rad_in, Color col_in):x(x_in), y(y_in), radius(rad_in), color(col_in){
            speed = 5;
            vX = speed;
            vY = speed;
        }
        void Draw(){
            DrawCircle(x, y, radius, color);
        }
        void Update(){
            if (!IsInArena()){
                float theta = atan2((y - screen_height/2.0f), (x - screen_width/2.0f));
                float rand_theta = (float)randInt(20, 45) * DEG2RAD;
                vX = cos(theta + rand_theta + PI) * speed;
                vY = sin(theta + rand_theta + PI) * speed;
           }
            x += vX;
            y += vY;
        }
        bool IsInArena(){
            float dx = screen_width/2.0f - x;
            float dy = screen_height/2.0f - y;
            float distance_from_center = dx * dx + dy * dy;
            float max_disctance_alowed = pow(ARENA_RADIUS - radius, 2);
            return distance_from_center <= max_disctance_alowed;
        }
};

int main(){
    InitWindow(screen_width, screen_height, "Window");
    SetTargetFPS(165);
    Arena arena(ARENA_RADIUS);
    Ball red_ball(300, 300, 30, RED);
    while (WindowShouldClose() == false){
        BeginDrawing();
        ClearBackground(BLACK);
        // Updating
        red_ball.Update();

        // Drawing
        arena.Draw();
        red_ball.Draw();
        EndDrawing();
    }

    CloseWindow();
}
