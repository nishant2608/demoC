//
// Created by shukr on 26-02-2026.
//

#ifndef DEMOC_SHAPE_H
#define DEMOC_SHAPE_H

enum class ShapeType {
    Circle,
    Triangle,
    Square,
    Rectangle,
    Polygon
};

class Shape {
    public:
    ShapeType type;

    explicit Shape(const ShapeType type) : type(type) {}

    [[nodiscard]] virtual float computeArea() const =0;
    virtual ~Shape()= default;

};


#endif //DEMOC_SHAPE_H