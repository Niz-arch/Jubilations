#include "tiktokHeader.h"



int main(){
    InitWindow(screen_width, screen_height, "Window");
    SetTargetFPS(165);
    Arena arena(ARENA_RADIUS);
    Ball red_ball(300, 300, 30, RED);
    Ball blue_ball(250, 250, 30, BLUE);
    Ball green_ball(400, 400, 30, GREEN);
    while (WindowShouldClose() == false){
        BeginDrawing();
        ClearBackground(BLACK);
        // Updating
        red_ball.Update();
        blue_ball.Update();
        green_ball.Update();

        // Drawing
        arena.Draw();
        red_ball.Draw();
        blue_ball.Draw();
        green_ball.Draw();
        EndDrawing();
    }

    CloseWindow();
}
