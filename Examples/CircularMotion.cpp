#include <iostream>

#include <SFML/Graphics.hpp>
#include <chrono>
#include "../Shapes/Shape.h"
#include "../Shapes/Square.h"
#include "../Shapes/Rectangle.h"
#include "../RigidBody.h"


using namespace std;


Vector2 centripetal_acceleration(Vector2 position,Vector2 centre,float speed){
    position = position - centre;
    Vector2 unit = position/position.magnitude();
    unit = unit*(-1);
    float accl = speed * speed;
    accl = accl/position.magnitude();
    unit = unit*accl;
    return unit;
}

void drawCircularMotion(){
    cout<<"Example of Circular motion"<<endl;
    sf::RenderWindow window(sf::VideoMode({1200, 800}), "My window");
    window.setFramerateLimit(144);
    auto prev = chrono::high_resolution_clock::now();
    Square* gol = new Square(20.0f);
    RigidBody* body = new RigidBody(1,gol,Vector2(500,400));
    body->set_velocity(Vector2(0.0f,-20.0f));
    body->set_angular_velocity(0.2f);
    // run the program as long as the window is open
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
        body->set_acceleration(centripetal_acceleration(body->get_position(),Vector2(600,400),20));

        auto next = chrono::high_resolution_clock::now();
        const auto delta = chrono::duration_cast<chrono::milliseconds>(next-prev).count();
        const float delta_s = delta/1000.0;
        body->update(delta_s);
        prev = next;
        cout<<delta<<endl;
        // draw everything here...
        // window.draw(...);
        sf::RectangleShape shape({gol->get_length(),gol->get_length()});
        shape.setFillColor(sf::Color::Green);
        shape.setPosition({body->get_position().get_x(),body->get_position().get_y()});
        shape.setRotation(sf::radians(body->get_rotation()));
        shape.setOrigin({(shape.getSize().x)/2,(shape.getSize().y)/2});

        sf::CircleShape sun(30.0f);
        sun.setFillColor(sf::Color::Yellow);
        sun.setPosition({600.0f,400.0f});
        sun.setOrigin({sun.getRadius(),sun.getRadius()});
        window.draw(shape);
        window.draw(sun);
        // end the current frame
        window.display();
    }
}


