//
// Created by shukr on 26-02-2026.
//

#ifndef DEMOC_TRIANGLE_H
#define DEMOC_TRIANGLE_H
#include "Shape.h"
#include<vector>

#include "../Vector2.h"

class Triangle: public Shape {
private:
    float sides[3]{};
    std::vector<Vector2> local_vertices;
public:
    explicit Triangle(Vector2 world_vertices[3]) : Shape(ShapeType::Triangle) {
        const Vector2 sideA = world_vertices[1] - world_vertices[0];
        const Vector2 sideB = world_vertices[2] - world_vertices[1];
        const Vector2 sideC = world_vertices[0] - world_vertices[2];
        sides[0] = sideB.magnitude();
        sides[1] = sideC.magnitude();
        sides[2] = sideA.magnitude();
        Vector2 centroid = world_vertices[0] + world_vertices[1] + world_vertices[2];
        centroid = centroid / 3;
        local_vertices.push_back(world_vertices[0] - centroid);
        local_vertices.push_back(world_vertices[1] - centroid);
        local_vertices.push_back(world_vertices[2] - centroid);
    }

    [[nodiscard]] float computeArea() const override;
};


#endif //DEMOC_TRIANGLE_H