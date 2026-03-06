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
    CircularWorld* world = new CircularWorld(1200,800,0.8);
    for(int i=0;i<10;i++){
        Circle* gol = new Circle(10.0f);
        RigidBody* body = new RigidBody(1,gol,Vector2(200+50*i,500-10*i));
        body->set_velocity(Vector2(90.0f-i,5*i));
        world->addRigidBody(body);
    }
    
    // run the program as long as the window is open
    world->drawWorld(window);
}