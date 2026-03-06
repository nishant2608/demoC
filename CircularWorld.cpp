#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <chrono>
#include <vector>
#include<iostream>
#include "RigidBody.h"
#include "Shapes/Circle.h"

class CircularWorld{
private:
    float length;
    float width;
    float restitution;
    sf::SoundBuffer soundBuffer;
    sf::Sound* sound=nullptr;
    std::vector<RigidBody*> bodies{};

    bool detectCollision(RigidBody* b1,RigidBody *b2){
        Vector2 dist = (b1->get_position()-b2->get_position());
        Circle* c1=dynamic_cast<Circle*>(b1->get_shape());
        Circle* c2=dynamic_cast<Circle*>(b2->get_shape());
        float sum_radius = c1->get_Radius()+c2->get_Radius();
        if(sum_radius>=dist.magnitude()){
            Vector2 rel_vel = b1->get_velocity()-b2->get_velocity();
            if(rel_vel%dist<=0){
                return true;
            }
            return false;
        }
        return false;
    }

    void resolveCollisionWithWall(RigidBody* b1){
        float x = b1->get_position().get_x();
        float y = b1->get_position().get_y();
        Circle* c1=dynamic_cast<Circle*>(b1->get_shape());
        Vector2 v1 = b1->get_velocity();
        if(x+c1->get_Radius()>=length && v1.get_x()>0){
            v1.set_x(0.0f-restitution*v1.get_x());
            b1->set_velocity(v1);
            if(v1.get_x()<-20){
                sound->play();
            }
        }
        else if(x-c1->get_Radius()<=0 && v1.get_x()<0){
            v1.set_x(0.0f-restitution*v1.get_x());
            b1->set_velocity(v1);
            if(v1.get_x()>20){
                sound->play();
            }
        }
        if(y+c1->get_Radius()>=width && v1.get_y()>0){
            v1.set_y(0.0f-restitution*v1.get_y());
            b1->set_velocity(v1);
            if(v1.get_y()<-20){
                sound->play();
            }
        }
        else if(y-c1->get_Radius()<=0 && v1.get_y()<0){
            v1.set_y(0.0f-restitution*v1.get_y());
            b1->set_velocity(v1);
            if(v1.get_y()>20){
                sound->play();
            }
        }
    }

    void resolveCollision(RigidBody* b1,RigidBody *b2){
        Vector2 dist = b2->get_position()-b1->get_position();
        dist = dist/dist.magnitude();
        Vector2 v1per = b1->get_velocity().projection(dist);
        v1per = b1->get_velocity() - v1per;
        Vector2 v2per = b2->get_velocity().projection(dist);
        v2per = b2->get_velocity() - v2per;
        float u1 = b1->get_velocity().cosine(dist) * b1->get_velocity().magnitude();
        float u2 = b2->get_velocity().cosine(dist) * b2->get_velocity().magnitude(); 
        float mf1 =(b2->get_inverse_mass()-(restitution*b1->get_inverse_mass()))/(b2->get_inverse_mass()+b1->get_inverse_mass());
        float mf2 = ((1+restitution)*b1->get_inverse_mass())/(b2->get_inverse_mass()+b1->get_inverse_mass());

        float v1 = mf1* u1 + mf2 * u2;
        float v2 = v1-restitution*(u2-u1);
        b1->set_velocity(dist*v1 + v1per);
        b2->set_velocity(dist*v2 + v2per);
        if(b1->get_velocity().magnitude()>20 || b2->get_velocity().magnitude()>20){
            sound->play();
        }
    }

public:
    CircularWorld(float l, float w): length(l), width(w), restitution(1), soundBuffer("E:/Quest/demoC/game-ball-tap.wav"){
        this->sound = new sf::Sound(soundBuffer);
    };
    CircularWorld(float l, float w,float e): length(l), width(w), restitution(e), soundBuffer("E:/Quest/demoC/game-ball-tap.wav"){
        sound = new sf::Sound(soundBuffer);
    };
    void addRigidBody(RigidBody* b){
        Vector2 acl = b->get_acceleration();
        acl = acl + Vector2(0,98.1);
        b->set_acceleration(acl);
        this->bodies.push_back(b);
    }

    void update(float delta){
        for(int i=0;i<bodies.size();i++){
            bodies[i]->update(delta);
        }
        for(int i=0;i<bodies.size();i++){
            for(int j=i+1;j<bodies.size();j++){
                if(detectCollision(bodies[i],bodies[j])){
                    resolveCollision(bodies[i],bodies[j]);
                }
            }
            resolveCollisionWithWall(bodies[i]);
        }
    }

    void drawWorld(sf::RenderWindow &window){
        auto prev = std::chrono::high_resolution_clock::now();

        while (window.isOpen())
    {

        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // clear the window with black color
        window.clear(sf::Color::Black);

        auto next = std::chrono::high_resolution_clock::now();
        const auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(next-prev).count();
        const float delta_s = delta/1000.0;
        update(delta_s);
        prev = next;
        std::cout<<delta<<std::endl;
        // draw everything here...
        // window.draw(...);
        for(int i=0;i<bodies.size();i++){
            float radius = dynamic_cast<Circle*>(bodies[i]->get_shape())->get_Radius();
            sf::CircleShape shape(radius);
            shape.setOrigin({radius,radius});
            shape.setPosition({bodies[i]->get_position().get_x(),bodies[i]->get_position().get_y()});
            shape.setFillColor(sf::Color::Red);
            window.draw(shape);
        }
        // end the current frame
        window.display();
    }

        
    }
};