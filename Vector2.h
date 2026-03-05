//
// Created by shukr on 20-02-2026.
//
#ifndef DEMOC_VECTOR2_H
#define DEMOC_VECTOR2_H

#include <cmath>

class Vector2 {
private:
    float x;
    float y;
public:
    Vector2(const float x, const float y) {
        this->x = x;
        this->y = y;
    }
    [[nodiscard]] float get_x() const {
        return x;
    }

    void set_x(const float x_set) {
        this->x = x_set;
    }

    [[nodiscard]] float get_y() const {
        return y;
    }

    void set_y(const float y_set) {
        this->y = y_set;
    }

    void rotate(float theta);

    [[nodiscard]] float magnitude ()const;

    [[nodiscard]]float magnitude_squared() const;

    float operator%(const Vector2 &vector) const;
    Vector2 operator+(const Vector2 &vector) const;
    Vector2 operator-(const Vector2 &vector) const;
    Vector2 operator*(float scalar)const;
    Vector2 operator/(float scalar)const;
    float operator*(const Vector2 &vector)const;
    float cosine(const Vector2& vect)const;
    Vector2 projection(const Vector2& vect)const;

    ~Vector2();
};

#endif //DEMOC_VECTOR2_H