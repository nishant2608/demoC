#include "../LinearWorld.cpp"


class AtariWorld : public LinearWorld{

public:

    RigidBody* paddle = nullptr;

    AtariWorld(float l, float w, float e, RigidBody* pad) : LinearWorld(l,w,e){
        paddle = pad;
        addRigidBody(paddle);
    };

    void drawWorld(sf::RenderWindow &window)
    {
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
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)){
                paddle->set_velocity(Vector2(-300,0));
            }
            else if(!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)){
                paddle->set_velocity(Vector2(300,0));
            }
            else{
                paddle->set_velocity(Vector2(0,0));
            }
            for(auto it=collidingBodies.begin();it!=collidingBodies.end();it++){
                if(*it!=paddle && (*it)->get_shape()->type== ShapeType::Rectangle){
                    // (*it)->set_position((*it)->get_position()+Vector2(1200,0));
                    removeRigidBody(*it);
                }
            }
            auto next = std::chrono::high_resolution_clock::now();
            const auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(next - prev).count();
            const float delta_s = delta / 1000.0;
            update(delta_s);
            prev = next;
            std::cout << "Delta: " << delta << " ms, Bodies: " << bodies.size() << std::endl;
            // draw everything here...
            // window.draw(...);
            for (int i = 0; i < bodies.size(); i++)
            {
                if (bodies[i]->get_shape()->type == ShapeType::Circle)
                {
                    float radius = dynamic_cast<Circle *>(bodies[i]->get_shape())->get_Radius();
                    sf::CircleShape shape(radius);
                    shape.setOrigin({radius, radius});
                    shape.setPosition({bodies[i]->get_position().get_x(), bodies[i]->get_position().get_y()});
                    shape.setFillColor(sf::Color::Red);
                    window.draw(shape);
                }
                else{
                    float rect_length = dynamic_cast<Rectangle *>(bodies[i]->get_shape())->get_length();
                    float rect_width = dynamic_cast<Rectangle *>(bodies[i]->get_shape())->get_width();
                    sf::RectangleShape shape({rect_length,rect_width});
                    shape.setOrigin({rect_length/2.0f,rect_width/2.0f});
                    shape.setPosition({bodies[i]->get_position().get_x(), bodies[i]->get_position().get_y()});
                    shape.setFillColor(sf::Color::Green);
                    window.draw(shape);
                }
            }
            // end the current frame
            window.display();
        }
    }

};