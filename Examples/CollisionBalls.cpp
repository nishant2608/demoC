#include <iostream>

#include <SFML/Graphics.hpp>
#include <chrono>
#include "../Shapes/Shape.h"
#include "../Shapes/Circle.h"
#include "../Shapes/Rectangle.h"
#include "../RigidBody.h"
#include "../CircularWorld.cpp"

using namespace std;

void drawCollisionBalls(){
    cout<<"Example of colliding balls"<<endl;
    sf::RenderWindow window(sf::VideoMode({1200, 800}), "My window");
    window.setFramerateLimit(144);
    CircularWorld* world = new CircularWorld(1200,800);
    for(int i=0;i<35;i++){
        Circle* gol = new Circle(20.0f);
        RigidBody* body = new RigidBody(1,gol,Vector2(200+25*i,25*i));
        body->set_velocity(Vector2(90.0f-i,-60.0f+i));
        world->addRigidBody(body);
    }
    
    // run the program as long as the window is open
    world->drawWorld(window);
}