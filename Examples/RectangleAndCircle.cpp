#include <iostream>

#include <SFML/Graphics.hpp>
#include <chrono>
#include "../Shapes/Shape.h"
#include "../Shapes/Circle.h"
#include "../Shapes/Rectangle.h"
#include "../RigidBody.h"

using namespace std;

void drawRectangleAndCircle(){
    cout<<"Example of Rectangle and Circle"<<endl;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");
    window.setFramerateLimit(144);
    auto prev = chrono::high_resolution_clock::now();
    auto* boxShape = new Rectangle(120.0f,50.0f);
    auto* golShape = new Circle(100.0f);
    RigidBody *box = new RigidBody(1,boxShape,Vector2(200.0f,100.0f));
    RigidBody *gol = new RigidBody(1,golShape,Vector2(600.0f,500.0f));
    box->set_velocity(Vector2(20.0f,10.0f));
    gol->set_velocity(Vector2(-10.0f,-10.0f));
    gol->set_acceleration(Vector2(0,-5.0f));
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
        auto next = chrono::high_resolution_clock::now();
        const auto delta = chrono::duration_cast<chrono::milliseconds>(next-prev).count();
        const float delta_s = delta/1000.0;
        box->update(delta_s);
        gol->update(delta_s);
        prev = next;
        cout<<delta<<endl;
        // draw everything here...
        // window.draw(...);
        sf::RectangleShape shape({boxShape->get_length(),boxShape->get_width()});
        shape.setPosition({box->get_position().get_x()-60.0f,box->get_position().get_y()-25.0f});
        shape.setFillColor(sf::Color::Blue);

        sf::CircleShape circle_shape(golShape->get_Radius());
        circle_shape.setPosition({gol->get_position().get_x(),gol->get_position().get_y()});
        circle_shape.setFillColor(sf::Color::Magenta);

        window.draw(shape);
        window.draw(circle_shape);
        // end the current frame
        window.display();
    }
}