#include <raylib.h>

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

int main(){
    InitWindow(screen_width, screen_height, "Window");
    SetTargetFPS(165);
    Arena arena(ARENA_RADIUS);
    while (WindowShouldClose() == false){
        BeginDrawing();

        ClearBackground(BLACK);
        arena.Draw();
        EndDrawing();
    }

    CloseWindow();
}
