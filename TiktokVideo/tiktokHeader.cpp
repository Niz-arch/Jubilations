#include "tiktokHeader.h"
#include <raylib.h>

Arena::Arena(float radius_in): radius(radius_in){
    x = screen_width / 2.0f;
    y = screen_height / 2.0f;
    color = WHITE;

    balls.push_back(new Ball(300, 300, 30, RED));
    balls.push_back(new Ball(400, 500, 30, GREEN));
    balls.push_back(new Ball(400, 300, 30, YELLOW));
    balls.push_back(new Ball(400, 400, 30, BLUE));
}

Arena::~Arena(){
    for (Ball* ball : balls){
        delete ball;
    }
}

void Arena::Draw(){
    DrawRing({x, y}, radius, radius + 10, 0.0f, 360.0f, 0, color);
    for (Ball* ball : balls){
        ball->Draw();
    }
}

void Arena::Update(){
    for (Ball* ball : balls){
        ball->Update();
    }
    IfCollision();
    CheckLineCollisions();
}

void Arena::IfCollision(){
    for (size_t i = 0; i < balls.size(); i++){
        for (size_t j = i + 1; j < balls.size(); j++){
            if (CheckBallCollision(*balls[i], *balls[j])){
                ResolveCollision(*balls[i], *balls[j]);
            }
        }
    }
}

void Arena::CheckLineCollisions(){
    for (Ball* ball : balls){
        for (Ball* other : balls){
            if (ball == other) continue;

            for (int k = (int)other->lines.size() - 1; k >= 0; k--){
                if (CheckBallLineCollision(*ball, *other->lines[k])){
                    delete other->lines[k];
                    other->lines.erase(other->lines.begin() + k);
                }
            }
        }
    }
}


Ball::Ball(float x_in, float y_in, float rad_in, Color col_in)
    : x(x_in), y(y_in), radius(rad_in), color(col_in){
    baseSpeed = 4.0f;
    speed = baseSpeed;
    vX = speed;
    vY = speed;
}

Ball::~Ball(){
    for (BallLines* line : lines){
        delete line;
    }
}

void Ball::Draw(){
    DrawCircle(x, y, radius, color);
    for (BallLines* line : lines){
        line->Draw();
    }
}

void Ball::UpdateSpeedFromLines(){
    speed = std::clamp(baseSpeed + (float)lines.size() * BASE_LINE_SPEED_FACTOR,
                        MIN_BALL_SPEED, MAX_BALL_SPEED);

    float currentMag = std::sqrt(vX * vX + vY * vY);
    if (currentMag > 0.0001f){
        vX = (vX / currentMag) * speed;
        vY = (vY / currentMag) * speed;
    }
}

void Ball::Update(){
    UpdateSpeedFromLines();

    float cx = screen_width / 2.0f;
    float cy = screen_height / 2.0f;
    float dx = x - cx;
    float dy = y - cy;
    float dist = std::sqrt(dx * dx + dy * dy);

    float maxDist = ARENA_RADIUS - radius;
    if (dist > maxDist){
        if (dist < 0.0001f){
            dist = 0.0001f;
            dx = 0.0001f;
        }

        float nx = dx / dist;
        float ny = dy / dist;

        x = cx + nx * maxDist;
        y = cy + ny * maxDist;

        float dot = vX * nx + vY * ny;
        vX -= 2.0f * dot * nx;
        vY -= 2.0f * dot * ny;

        Vector2 contactPoint = { x + nx * radius, y + ny * radius };
        lines.push_back(new BallLines(contactPoint, this, color));
    }

    x += vX;
    y += vY;
}


void BallLines::Draw(){
    DrawLineV(point, {ball->x, ball->y}, color);
}

float DistanceBetweenBalls(const Ball& ball1, const Ball& ball2){
    float dx = ball2.x - ball1.x;
    float dy = ball2.y - ball1.y;
    return std::sqrt((dx * dx) + (dy * dy));
}

bool CheckBallCollision(const Ball& ball1, const Ball& ball2){
    float dx = ball2.x - ball1.x;
    float dy = ball2.y - ball1.y;

    float distance_squared = (dx * dx) + (dy * dy);

    float combined_radii = ball1.radius + ball2.radius;
    float radii_squared = combined_radii * combined_radii;

    return distance_squared <= radii_squared;
}

void ResolveCollision(Ball& ball1, Ball& ball2){
    float dx = ball2.x - ball1.x;
    float dy = ball2.y - ball1.y;
    float distance = DistanceBetweenBalls(ball1, ball2);

    if (distance < 0.0001f){
        dx = 0.01f;
        distance = 0.01f;
    }

    float nx = dx / distance;
    float ny = dy / distance;

    float overlap = (ball1.radius + ball2.radius) - distance;
    if (overlap > 0){
        ball1.x -= nx * overlap / 2.0f;
        ball1.y -= ny * overlap / 2.0f;
        ball2.x += nx * overlap / 2.0f;
        ball2.y += ny * overlap / 2.0f;
    }

    float relVx = ball2.vX - ball1.vX;
    float relVy = ball2.vY - ball1.vY;
    float relDotNormal = relVx * nx + relVy * ny;

    if (relDotNormal > 0) return;

    float impulse = relDotNormal;
    ball1.vX += impulse * nx;
    ball1.vY += impulse * ny;
    ball2.vX -= impulse * nx;
    ball2.vY -= impulse * ny;
}

bool CheckBallLineCollision(const Ball& checker, const BallLines& line){
    Vector2 a = line.point;
    Vector2 b = { line.ball->x, line.ball->y };

    float abx = b.x - a.x;
    float aby = b.y - a.y;
    float apx = checker.x - a.x;
    float apy = checker.y - a.y;

    float abLenSq = abx * abx + aby * aby;
    float t = (abLenSq > 0.0001f) ? (apx * abx + apy * aby) / abLenSq : 0.0f;
    t = std::clamp(t, 0.0f, 1.0f);

    float closestX = a.x + abx * t;
    float closestY = a.y + aby * t;

    float dx = checker.x - closestX;
    float dy = checker.y - closestY;
    float distSq = dx * dx + dy * dy;

    return distSq <= checker.radius * checker.radius;
}
