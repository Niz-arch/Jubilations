#include "tiktokHeader.h"

int main(){
    InitWindow(screen_width, screen_height, "Window");
    SetTargetFPS(165);
    Arena arena(ARENA_RADIUS);

    while (WindowShouldClose() == false){
        BeginDrawing();
        ClearBackground(BLACK);
        // Updating
        arena.Update();

        // Drawing
        arena.Draw();

        EndDrawing();
    }

    CloseWindow();
}
