//
// Created by shukr on 20-02-2026.
//

#ifndef DEMOC_PARTICLE_H
#define DEMOC_PARTICLE_H
#include "Vector2.h"


class Particle {

private:
    float inverseMass;
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;

public:
    Particle(const float inverseMass, const Vector2& position, const Vector2& velocity, const Vector2 &acceleration) : position(position.get_x(), position.get_y()),
        velocity(velocity.get_x(), velocity.get_y()),
        acceleration(acceleration.get_x(), acceleration.get_y()) {
        this->inverseMass = inverseMass;
    }

    Particle(const float inverseMass, const Vector2& position, const Vector2& velocity) : position(position.get_x(),position.get_y()), velocity(velocity.get_x(),velocity.get_y()), acceleration(0,0) {
        this->inverseMass = inverseMass;
    }

    Particle(const float inverseMass, const Vector2& position) : position(position.get_x(),position.get_y()), velocity(0,0), acceleration(0,0) {
        this->inverseMass = inverseMass;
    }

    [[nodiscard]] float get_inverse_mass() const {
        return inverseMass;
    }

    [[nodiscard]] Vector2 get_position() const {
        return position;
    }

    [[nodiscard]] Vector2 get_velocity() const {
        return velocity;
    }

    [[nodiscard]] Vector2 get_acceleration() const {
        return acceleration;
    }

    void set_inverse_mass(const float inverse_mass) {
        inverseMass = inverse_mass;
    }

    void set_position(const Vector2& set_position) {
        this->position.set_x(set_position.get_x());
        this->position.set_y(set_position.get_y());
    }

    void set_velocity(const Vector2& set_velocity) {
        this->velocity.set_x(set_velocity.get_x());
        this->velocity.set_y(set_velocity.get_y());
    }

    void set_acceleration(const Vector2& set_acceleration) {
        this->acceleration.set_x(set_acceleration.get_x());
        this->acceleration.set_y(set_acceleration.get_y());
    }

    void update(float delta_time);
};


#endif //DEMOC_PARTICLE_H