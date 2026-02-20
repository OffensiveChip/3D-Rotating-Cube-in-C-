#include "raylib.h"
#include <cmath>
#include <list>
#include <vector>
#include <string>
struct Point {
    float x;
    float y;
    float z;
};
float dz = 1;
int wWidth = 800;
int wHeight = 800;

auto backGround = BLACK;
auto foreGround = BLUE;

void clear() {
    ClearBackground(backGround);
}

Point screen(const Point& p) {
    return {(p.x + 1)/2*wWidth,
    (1-(p.y + 1)/2)*wHeight,
    p.z};
}

void point(const Point& p) {
    const int s = 20;
    DrawRectangle(p.x - s/2, p.y - s/2, s, s, foreGround);
}
Point project(const Point& p) {
    return {
        p.x/p.z,
        p.y/p.z,
        0
    };
}
void drawPoint(float x,float y,float z) {
    Point temps2 = project({x,y,z});
    Point temps = screen(temps2);
    point(temps);
}

Point rotatation(const Point& p, float angle) {
    float x1 = p.x*cosf(angle) - p.z*sinf(angle);
    float z1 = p.x*sinf(angle) + p.z*cosf(angle);
    float y1 = p.y*cosf(angle/2) - z1*sinf(angle/2);
    float z2 = p.y*sinf(angle/2) + z1*cosf(angle/2);
    return {
        x1,
        y1,
        z2
    };
}
void lineConnect(const Point& p1, const Point& p2){
    Point track1 = screen(project(p1));
    Point track2 = screen(project(p2));
    DrawLine(track1.x, track1.y, track2.x, track2.y, foreGround);
}
const Point vs[] = {
        {0.25,0.25,0.35},
        {-0.25,0.25,0.35},
        {-0.25,-0.25,0.35},
        {0.25,-0.25,0.35},

        {0.25,0.25,-0.35},
        {-0.25,0.25,-0.35},
        {-0.25,-0.25,-0.35},
        {0.25,-0.25,-0.35},
    };

std::vector<std::vector<int>> list_Of_lists = {
    {0,1,2,3},
    {4,5,6,7},
    {0,4},
    {1,5},
    {2,6},
    {3,7}
};

float angle = 0;
int main()
{
    Point p;
    InitWindow(wWidth, wHeight, "raylib cube");

    SetTargetFPS(60);
    std::string textTitle = "Cube done in Raylib!";
    float measurementTitle = MeasureText(textTitle.c_str(), 30);
    while (!WindowShouldClose())
    {
        //dz += 1*GetFrameTime();
        angle += M_PI*GetFrameTime();
        BeginDrawing();
        ClearBackground(backGround);
        clear();
        /*
        for(const Point& cords : vs){
            Point rot = rotatation(cords, angle);
            drawPoint(rot.x,rot.y,rot.z+dz);
        }
            */
        for(const auto f : list_Of_lists){
            for(int i = 0; i < f.size(); i++){
                const auto a = vs[f[i]];
                const auto b = vs[f[(i+1)%f.size()]];
                Point rot = rotatation(a, angle);
                Point rot2 = rotatation(b, angle);
                lineConnect({rot.x, rot.y, rot.z+dz}, {rot2.x,rot2.y,rot2.z+dz});
            }
        }
        DrawText(textTitle.c_str(), wWidth/2 - (measurementTitle/2), 100, 30, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
