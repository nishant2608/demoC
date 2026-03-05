//
// Created by shukr on 28-02-2026.
//

#ifndef DEMOC_RIGIDBODY_H
#define DEMOC_RIGIDBODY_H
#include "Vector2.h"
#include "Shapes//Shape.h"

class RigidBody {
private:
    float inverseMass;
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;
    float rotation;
    float angular_velocity;
    Shape* shape;
public:
    RigidBody(const float inverseMass, Shape* shape,const Vector2& position, const Vector2& velocity, const Vector2& acceleration, const float angular_velocity): inverseMass(inverseMass), position(position.get_x(),position.get_y()), velocity(velocity.get_x(),velocity.get_y()), acceleration(acceleration.get_x(),acceleration.get_y()), rotation(0), angular_velocity(angular_velocity), shape(shape) {}
    RigidBody(const float inverseMass, Shape* shape,const Vector2& position): inverseMass(inverseMass), position(position.get_x(),position.get_y()), velocity(0,0), acceleration(0,0), rotation(0), angular_velocity(0), shape(shape) {}

    [[nodiscard]] float get_inverse_mass() const {
        return inverseMass;
    }

    void set_inverse_mass(const float inverse_mass) {
        inverseMass = inverse_mass;
    }

    [[nodiscard]] Vector2 get_position() const {
        return position;
    }

    void set_position(const Vector2 &position) {
        this->position.set_x(position.get_x());
        this->position.set_y(position.get_y());
    }

    [[nodiscard]] Vector2 get_velocity() const {
        return velocity;
    }

    void set_velocity(const Vector2 &velocity) {
        this->velocity.set_x(velocity.get_x());
        this->velocity.set_y(velocity.get_y());
    }

    [[nodiscard]] Vector2 get_acceleration() const {
        return acceleration;
    }

    void set_acceleration(const Vector2 &acceleration) {
        this->acceleration.set_x(acceleration.get_x());
        this->acceleration.set_y(acceleration.get_y());
    }

    [[nodiscard]] float get_rotation() const {
        return rotation;
    }

    void set_rotation(float rotation) {
        this->rotation = rotation;
    }

    [[nodiscard]] float get_angular_velocity() const {
        return angular_velocity;
    }

    void set_angular_velocity(float angular_velocity) {
        this->angular_velocity = angular_velocity;
    }

    [[nodiscard]] Shape * get_shape() const {
        return shape;
    }

    void set_shape(Shape *shape) {
        this->shape = shape;
    }

    void update(float delta_time);
};


#endif //DEMOC_RIGIDBODY_H