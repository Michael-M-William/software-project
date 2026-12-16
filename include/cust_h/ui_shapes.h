#pragma once
#include "ui_state.h"
#include <vector>

struct point
{
    int x;
    int y;
    point() { x = 0; y = 0; }
    point(int Val1, int Val2) { x = Val1; y = Val2; }
};

extern std::vector<point> poly;

bool Take_Two_pos();
bool Take_One_pos();
void Draw_Rec();
void Draw_circle();
void Draw_Polygon();