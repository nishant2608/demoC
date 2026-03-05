//
// Created by shukr on 20-02-2026.
//

#include "Particle.h"

void Particle::update(const float delta_time) {
    set_position(this->get_position()+this->get_velocity()*delta_time);
    set_velocity(this->get_velocity()+this->get_acceleration()*delta_time);
}
