#include <iostream>

#include <SFML/Graphics.hpp>
#include <chrono>
#include "../Shapes/Shape.h"
#include "../Shapes/Circle.h"
#include "../Shapes/Rectangle.h"
#include "../RigidBody.h"
#include "../LinearWorld.cpp"

using namespace std;

void drawLinearDemo(){
    cout<<"Example of linear world"<<endl;
    sf::RenderWindow window(sf::VideoMode({1200, 800}), "My window");
    window.setFramerateLimit(144);
    LinearWorld* world = new LinearWorld(1200,800,1);
    for(int i=0;i<10;i++){
        Circle* gol = new Circle(20.0f);
        RigidBody* ball = new RigidBody(1,gol,Vector2(400,30+80*i));
        ball->set_velocity(Vector2(40,35));
        world->addRigidBody(ball);

        Rectangle* rect = new Rectangle(60,40);
        RigidBody* box = new RigidBody(0.5,rect,Vector2(800,20+80*i));
        box->set_velocity(Vector2(-45,-60+12*i));
        world->addRigidBody(box);
    }

    
    // run the program as long as the window is open
    world->drawWorld(window);
}