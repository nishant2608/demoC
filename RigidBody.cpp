//
// Created by shukr on 28-02-2026.
//

#include "RigidBody.h"

void RigidBody::update(const float delta_time) {
    set_position(this->get_position()+this->get_velocity()*delta_time);
    set_velocity(this->get_velocity()+this->get_acceleration()*delta_time);
    set_rotation(this->get_rotation()+this->get_angular_velocity()*delta_time);
}