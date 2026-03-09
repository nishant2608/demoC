#include <iostream>

#include <SFML/Graphics.hpp>
#include <chrono>
#include "../Shapes/Shape.h"
#include "../Shapes/Circle.h"
#include "../Shapes/Rectangle.h"
#include "../RigidBody.h"
#include "AtariWorld.cpp"

using namespace std;

void drawAtariDemo()
{
    cout << "Example of Atari world" << endl;
    sf::RenderWindow window(sf::VideoMode({1200, 800}), "My window");
    window.setFramerateLimit(144);
    Rectangle *paddleShape = new Rectangle(100, 20);
    RigidBody *paddle = new RigidBody(0, paddleShape, Vector2(600, 700));
    AtariWorld *world = new AtariWorld(1200, 800, 1,paddle);
    Circle *gol = new Circle(10.0f);
    RigidBody *ball = new RigidBody(1, gol, Vector2(600, 680));
    ball->set_velocity(Vector2(400, -350));
    world->addRigidBody(ball);
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 15; j++)
        {
            Rectangle *rect = new Rectangle(50, 20);
            RigidBody *box = new RigidBody(0, rect, Vector2(250+60*j,100+30*i));
            box->set_velocity(Vector2(0,0));
            world->addRigidBody(box);
        }
    }

    // run the program as long as the window is open
    world->drawWorld(window);
}