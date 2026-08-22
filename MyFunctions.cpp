#include "MyFunctions.h"
#include <cmath>
#include <raylib.h>

int randInt(int start, int finish){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(start, finish);
    return distrib(gen);
}

double randGaussian(int mean, int deviation){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<double> distrib(mean, deviation);
    return distrib(gen);
}

Color randColor(){
    unsigned char red = randInt(0, 255);
    unsigned char green = randInt(0, 255);
    unsigned char blue = randInt(0, 255);
    unsigned char hue = randInt(0, 255);
    return (Color) {red, green, blue, 255};
}


void DrawRectangle3D(Vector3 center, float width, float height, float theta, float phi, Color color){
    float ct = cosf(theta * DEG2RAD), st = sinf(theta * DEG2RAD);
    float cp = cosf(phi * DEG2RAD), sp = sinf(phi * DEG2RAD);

    float lx[4] = {-width/2, width/2, width/2, -width/2};
    float lz[4] = {-height/2, -height/2, height/2, height/2};

    Vector3 v[4];
    for (int i = 0; i < 4; i++) {
        float y1 = -lz[i] * sp;
        float z1 =  lz[i] * cp;
        v[i].x = center.x + lx[i]*ct - z1*st;
        v[i].y = center.y + y1;
        v[i].z = center.z + lx[i]*st + z1*ct;
    }
    // front-facing pair
    DrawTriangle3D(v[0], v[3], v[2], color);
    DrawTriangle3D(v[2], v[1], v[0], color);
    // back-facing pair (because triangles color just one side depending on points order)
    DrawTriangle3D(v[2], v[3], v[0], color);
    DrawTriangle3D(v[0], v[1], v[2], color);
}
