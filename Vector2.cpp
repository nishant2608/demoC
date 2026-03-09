//
// Created by shukr on 20-02-2026.
//

#include "Vector2.h"
#include <cmath>

float Vector2::magnitude() const {
    const float sq_magnitude = this->x * x + this->y * y;
    return std::sqrt(sq_magnitude);
}

float Vector2::magnitude_squared() const{
    const float sq_magnitude = this->x * x + this->y * y;
    return sq_magnitude;
}

float Vector2::operator%(const Vector2 & vector) const{
    const float value = this->x * vector.get_x() + this->y * vector.get_y();
    return value;
}

Vector2 Vector2::operator+(const Vector2 & vector) const {
    const float x_value = this->x + vector.get_x();
    const float y_value = this->y + vector.get_y();
    return Vector2(x_value, y_value);
}

Vector2 Vector2::operator-(const Vector2 & vector) const {
    const float x_value = this->x - vector.get_x();
    const float y_value = this->y - vector.get_y();
    return Vector2(x_value, y_value);
}

Vector2 Vector2::operator*(const float scalar) const {
    const float x_value = this->x * scalar;
    const float y_value = this->y * scalar;
    return Vector2(x_value, y_value);
}

Vector2 Vector2::operator/(const float scalar) const {
    const float x_value = this->x / scalar;
    const float y_value = this->y / scalar;
    return Vector2(x_value, y_value);
}

float Vector2::operator*(const Vector2 &vector) const {
    const float value = this->x * vector.get_y() - this->y * vector.get_x();
    return value;
}

void Vector2::rotate(const float theta) {
    const float y_new = this->y * std::cos(theta) + this->x * std::sin(theta);
    const float x_new = this->x * std::cos(theta) - this->y * std::sin(theta);
    this->x = x_new;
    this->y = y_new;
}

float Vector2::cosine(const Vector2& vec)const {
    float dot_p = this->x * vec.get_x() + this->y * vec.get_y();
    if(this->magnitude() < 0.0001f || vec.magnitude()<0.0001f) return 1;
    dot_p = dot_p/this->magnitude();
    dot_p = dot_p/vec.magnitude();
    return dot_p;
}

Vector2 Vector2::projection(const Vector2& vec)const{
    float mag = vec.magnitude();
    if (mag < 0.0001f) return Vector2(0, 0);  // Prevent division by zero
    Vector2 unit = vec / mag;
    unit = unit * this->magnitude() * cosine(vec);
    return unit;
}

Vector2::~Vector2() = default;
