#include "tiktokHeader.h"
#include <cmath>

Arena::Arena(float radius_in): radius(radius_in){
    x = screen_width/2.0;
    y = screen_height/2.0;
    color = WHITE;
}

void Arena::Draw(){
    DrawRing({x, y}, radius, radius + 10, 0.0f, 360.0f, 0, color);
}

Ball::Ball(float x_in, float y_in, float rad_in, Color col_in):x(x_in), y(y_in), radius(rad_in), color(col_in){
    speed = 5;
    vX = speed;
    vY = speed;
}

void Ball::Draw(){
    DrawCircle(x, y, radius, color);
    for (BallLines* line: lines){
        line->Draw();
    }
}

void Ball::Update(){
    float dx = screen_width/2.0f - x;
    float dy = screen_height/2.0f - y;
    float distance_from_center = dx * dx + dy * dy;

    if (!IsInArena(distance_from_center)){
        float theta = atan2((y - screen_height/2.0f), (x - screen_width/2.0f));
        UpdateAngle(theta);
        float h_temp = radius + std::sqrt(distance_from_center);
        Vector2 new_position = {h_temp * cos(theta) + screen_width/2.0f, h_temp * sin(theta) + screen_height/2.0f};
        lines.push_back(new BallLines(new_position, this));
    }

    x += vX;
    y += vY;
}

bool Ball::IsInArena(float distance_from_center){
    float max_disctance_alowed = pow(ARENA_RADIUS - radius, 2);
    return distance_from_center <= max_disctance_alowed;
}

void Ball::UpdateAngle(float theta){
    float rand_theta = (float)randInt(20, 45) * DEG2RAD;
    vX = cos(theta + rand_theta + PI) * speed;
    vY = sin(theta + rand_theta + PI) * speed;
}


void BallLines::Draw(){
    DrawLineV(position, {ball->x, ball->y}, ball->color);
}
