#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "../MyFunctions.h"

constexpr int screen_width = 800;
constexpr int screen_height = 800;
constexpr int ARENA_RADIUS = 350;

class BallLines;

class Arena{
    public:
        float x, y;
        float radius;
        Color color;
        Arena(float radius_in);
        void Draw();
};

class Ball{
    public:
        // attributes
        float x,y;
        float radius;
        Color color;
        float speed;
        float vX, vY;
        std::vector<BallLines*> lines;

        // functions
        Ball(float x_in, float y_in, float rad_in, Color col_in);
        void Draw();
        void Update();
        bool IsInArena(float distance_from_center);
        void UpdateAngle(float theta);
};

class BallLines{
    public:
        Vector2 position;
        Ball* ball;
        BallLines(Vector2 position_in, Ball* ball_in): position(position_in), ball(ball_in){}
        void Draw();
};
