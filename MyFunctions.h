#pragma once

#include <raylib.h>
#include <random>
#include <cmath>
#include <raymath.h>
#include <rlgl.h>

int randInt(int start, int finish);

double randGaussian(int mean, int deviation);

Color randColor();

void DrawRectangle3D(Vector3 center, float width, float height, float theta, float phi, Color color);
