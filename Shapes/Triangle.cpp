//
// Created by shukr on 26-02-2026.
//

#include "Triangle.h"

#include <cmath>

float Triangle::computeArea() const {
    float s = sides[0] + sides[1] + sides[2];
    s= s/2.0f;
    float sq_area = s*(s-sides[0])*(s-sides[1])*(s-sides[2]);
    sq_area = std::sqrt (sq_area);
    return sq_area;
}