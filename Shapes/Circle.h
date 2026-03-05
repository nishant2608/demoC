//
// Created by shukr on 26-02-2026.
//

#ifndef DEMOC_CIRCLE_H
#define DEMOC_CIRCLE_H
#include "Shape.h"


class Circle : public Shape{
private:
    float radius;
public:
    explicit Circle(const float radius) : Shape(ShapeType::Circle), radius(radius) {}
    [[nodiscard]] float computeArea() const override;
    [[nodiscard]] float get_Radius() const {
        return this->radius;
    }
    void set_Radius(const float r) {
        this->radius = r;
    }
};


#endif //DEMOC_CIRCLE_H