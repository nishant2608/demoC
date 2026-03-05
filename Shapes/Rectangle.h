//
// Created by shukr on 26-02-2026.
//

#ifndef DEMOC_RECTANGLE_H
#define DEMOC_RECTANGLE_H
#include "Shape.h"
#include <vector>

#include "../Vector2.h"


class Rectangle : public Shape{
public:
    void set_length(const float l) {
        this->length = l;
    }

    void set_width(const float w) {
        this->width = w;
    }

    [[nodiscard]] float get_length() const {
        return length;
    }

    [[nodiscard]] float get_width() const {
        return width;
    }

private:
    float length;
    float width;
    std::vector<Vector2> local_vertices;


    public:
    explicit Rectangle(const float l, const float w):Shape(ShapeType::Rectangle), length(l),width(w) {
        const Vector2 point1 = Vector2(length/2.0f, width/2.0f);
        local_vertices.push_back(point1);
        const Vector2 point2 = Vector2(-length/2.0f, width/2.0f);
        local_vertices.push_back(point2);
        const Vector2 point3 = Vector2(-length/2.0f, -width/2.0f);
        local_vertices.push_back(point3);
        const Vector2 point4 = Vector2(length/2.0f, -width/2.0f);
        local_vertices.push_back(point4);
    }

    [[nodiscard]] float computeArea() const override;
};


#endif //DEMOC_RECTANGLE_H