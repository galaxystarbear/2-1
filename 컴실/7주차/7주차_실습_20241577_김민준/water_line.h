//
//  water_line.h
//  firstSketch
//
//  Created by ¹Îµ¿Çö on 26/09/2019.
//

#ifndef water_line_h
#define water_line_h

#include "ofMain.h"

#define EPSILON 0.01

struct Dot {
    int x1;
    int y1;
    Dot(int _x1, int _y1) :x1(_x1), y1(_y1) {}
};

struct LineSegment {
    int x1, x2, y1, y2;

    int constant, slope, x_coef, y_coef;

    LineSegment(int _x1, int _y1, int _x2, int _y2) :x1(_x1), y1(_y1), x2(_x2), y2(_y2) {}

};
class WaterLine {

public:
    WaterLine(int num_of_line);
    ~WaterLine();

    void reset();

    void update();
    void draw();
    void calculate_path(LineSegment* lineseg, int num_of_line);

    Dot* path = NULL;

    float uniqueColor_r, uniqueColor_g, uniqueColor_b;
    float scale;
    int hexcolor;

    int path_idx;
    int draw_complete;
    int calc_complete;
    ofPoint start_dot;
    float dot_radius;

};

#endif /* water_line_h */
