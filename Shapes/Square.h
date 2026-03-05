//
// Created by shukr on 26-02-2026.
//

#ifndef DEMOC_SQUARE_H
#define DEMOC_SQUARE_H
#include "Shape.h"
#include <utility>
#include <vector>

#include "../Vector2.h"

class Square : public Shape {
private:
    float length;
    std::vector<Vector2> local_vertices;

public:
    explicit Square(const float length) : Shape(ShapeType::Square), length(length) {
        const Vector2 point1 = Vector2(length/2.0f, length/2.0f);
        local_vertices.push_back(point1);
        const Vector2 point2 = Vector2(-length/2.0f, length/2.0f);
        local_vertices.push_back(point2);
        const Vector2 point3 = Vector2(-length/2.0f, -length/2.0f);
        local_vertices.push_back(point3);
        const Vector2 point4 = Vector2(length/2.0f, -length/2.0f);
        local_vertices.push_back(point4);
    };

    [[nodiscard]] float get_length() const {
        return length;
    }

    void set_length(const float l) {
        this->length = l;
    }

    [[nodiscard]] float computeArea() const override;

};


#endif //DEMOC_SQUARE_H