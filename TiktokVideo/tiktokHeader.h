#pragma once

#include <cmath>
#include <algorithm>
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "../MyFunctions.h"

constexpr int screen_width = 800;
constexpr int screen_height = 800;
constexpr int ARENA_RADIUS = 350;

constexpr float BASE_LINE_SPEED_FACTOR = 0.3f;
constexpr float MIN_BALL_SPEED = 1.0f;
constexpr float MAX_BALL_SPEED = 15.0f;

class BallLines;
class Ball;

class Arena{
    public:
        float x, y;
        float radius;
        Color color;
        std::vector<Ball*> balls;

        Arena(float radius_in);
        ~Arena();

        void Draw();
        void Update();
        void IfCollision();
        void CheckLineCollisions();
};

class Ball{
    public:
        // attributes
        float x, y;
        float radius;
        Color color;
        float baseSpeed;
        float speed;
        float vX, vY;
        std::vector<BallLines*> lines;

        Ball(float x_in, float y_in, float rad_in, Color col_in);
        ~Ball();

        void Draw();
        void Update();
        void UpdateSpeedFromLines();
};

class BallLines{
    public:
        Vector2 point;
        Ball* ball;
        Color color;

        BallLines(Vector2 point_in, Ball* ball_in, Color color_in)
            : point(point_in), ball(ball_in), color(color_in){}

        void Draw();
};

bool CheckBallCollision(const Ball& ball1, const Ball& ball2);
float DistanceBetweenBalls(const Ball& ball1, const Ball& ball2);
void ResolveCollision(Ball& ball1, Ball& ball2);
bool CheckBallLineCollision(const Ball& checker, const BallLines& line);
