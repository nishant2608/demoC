#include <SFML/Graphics.hpp>
// #include <SFML/Audio.hpp>
#include <chrono>
#include <vector>
#include <set>
#include <iostream>
#include "RigidBody.h"
#include "Shapes/Circle.h"
#include "Shapes/Rectangle.h"

class LinearWorld
{
protected:
    float length;
    float width;
    float restitution;
    std::vector<RigidBody *> bodies{};
    std::set<RigidBody*> collidingBodies{};

private:
    bool detectCollisionCircles(RigidBody *b1, RigidBody *b2)
    {
        Vector2 dist = (b1->get_position() - b2->get_position());
        Circle *c1 = dynamic_cast<Circle *>(b1->get_shape());
        Circle *c2 = dynamic_cast<Circle *>(b2->get_shape());
        float sum_radius = c1->get_Radius() + c2->get_Radius();
        if (sum_radius >= dist.magnitude())
        {
            Vector2 rel_vel = b1->get_velocity() - b2->get_velocity();
            if (rel_vel % dist <= 0)
            {
                return true;
            }
            return false;
        }
        return false;
    }

    void resolveCollisionCircles(RigidBody *b1, RigidBody *b2)
    {
        Vector2 dist = b2->get_position() - b1->get_position();
        dist = dist / dist.magnitude();
        Vector2 v1per = b1->get_velocity().projection(dist);
        v1per = b1->get_velocity() - v1per;
        Vector2 v2per = b2->get_velocity().projection(dist);
        v2per = b2->get_velocity() - v2per;
        float u1 = b1->get_velocity().cosine(dist) * b1->get_velocity().magnitude();
        float u2 = b2->get_velocity().cosine(dist) * b2->get_velocity().magnitude();
        float mf1 = (b2->get_inverse_mass() - (restitution * b1->get_inverse_mass())) / (b2->get_inverse_mass() + b1->get_inverse_mass());
        float mf2 = ((1 + restitution) * b1->get_inverse_mass()) / (b2->get_inverse_mass() + b1->get_inverse_mass());

        float v1 = mf1 * u1 + mf2 * u2;
        float v2 = v1 - restitution * (u2 - u1);
        b1->set_velocity(dist * v1 + v1per);
        b2->set_velocity(dist * v2 + v2per);
    }

    void handleCollisionCircles(RigidBody *b1, RigidBody *b2)
    {
        if (detectCollisionCircles(b1, b2))
        {   
            collidingBodies.insert(b1);
            collidingBodies.insert(b2);
            resolveCollisionCircles(b1, b2);
        }
    }

    void resolveCollisionCircleWithWall(RigidBody *b1)
    {
        float x = b1->get_position().get_x();
        float y = b1->get_position().get_y();
        Circle *c1 = dynamic_cast<Circle *>(b1->get_shape());
        Vector2 v1 = b1->get_velocity();
        if (x + c1->get_Radius() >= length && v1.get_x() > 0)
        {
            v1.set_x(0.0f - restitution * v1.get_x());
            b1->set_velocity(v1);
            collidingBodies.insert(b1);
        }
        else if (x - c1->get_Radius() <= 0 && v1.get_x() < 0)
        {
            v1.set_x(0.0f - restitution * v1.get_x());
            b1->set_velocity(v1);
            collidingBodies.insert(b1);
        }
        if (y + c1->get_Radius() >= width && v1.get_y() > 0)
        {
            v1.set_y(0.0f - restitution * v1.get_y());
            b1->set_velocity(v1);
            collidingBodies.insert(b1);
        }
        else if (y - c1->get_Radius() <= 0 && v1.get_y() < 0)
        {
            v1.set_y(0.0f - restitution * v1.get_y());
            b1->set_velocity(v1);
            collidingBodies.insert(b1);
        }
    }

    float clamp(float value, float min, float max)
    {
        return std::max(min, std::min(value, max));
    }

    void handleCollisionCircleAndRectangle(RigidBody *ball, RigidBody *box)
    {
        Rectangle *rect = dynamic_cast<Rectangle *>(box->get_shape());
        float minX = box->get_position().get_x() - rect->get_length() / 2.0f;
        float maxX = box->get_position().get_x() + rect->get_length() / 2.0f;
        float minY = box->get_position().get_y() - rect->get_width() / 2.0f;
        float maxY = box->get_position().get_y() + rect->get_width() / 2.0f;
        Circle *gol = dynamic_cast<Circle *>(ball->get_shape());
        float r = gol->get_Radius();
        float cx = ball->get_position().get_x();
        float cy = ball->get_position().get_y();
        Vector2 closest = Vector2(clamp(cx, minX, maxX), clamp(cy, minY, maxY));
        // IMPORTANT: case of centre inside rectangle not handled yet.
        Vector2 dist = closest - ball->get_position();
        if (dist.magnitude() > r)
        {
            return;
        }
        collidingBodies.insert(ball);
        collidingBodies.insert(box);
        float penetration = r - dist.magnitude();
        dist = dist / dist.magnitude();
        float k_factor = ball->get_inverse_mass() / (ball->get_inverse_mass() + box->get_inverse_mass());
        ball->set_position(ball->get_position() - dist * k_factor * penetration);
        box->set_position(box->get_position() + dist * (1 - k_factor) * penetration);
        Vector2 v1per = ball->get_velocity().projection(dist);
        v1per = ball->get_velocity() - v1per;
        Vector2 v2per = box->get_velocity().projection(dist);
        v2per = box->get_velocity() - v2per;
        float u1 = ball->get_velocity().cosine(dist) * ball->get_velocity().magnitude();
        float u2 = box->get_velocity().cosine(dist) * box->get_velocity().magnitude();
        float mf1 = (box->get_inverse_mass() - (restitution * ball->get_inverse_mass())) / (box->get_inverse_mass() + ball->get_inverse_mass());
        float mf2 = ((1 + restitution) * ball->get_inverse_mass()) / (box->get_inverse_mass() + ball->get_inverse_mass());

        float v1 = mf1 * u1 + mf2 * u2;
        float v2 = v1 - restitution * (u2 - u1);
        ball->set_velocity(dist * v1 + v1per);
        box->set_velocity(dist * v2 + v2per);
    }

    void handleCollisionRectangleAndRectangle(RigidBody *box1, RigidBody *box2)
    {
        Rectangle *rect1 = dynamic_cast<Rectangle *>(box1->get_shape());
        Rectangle *rect2 = dynamic_cast<Rectangle *>(box2->get_shape());

        // Get AABB bounds for both rectangles
        float min1X = box1->get_position().get_x() - rect1->get_length() / 2.0f;
        float max1X = box1->get_position().get_x() + rect1->get_length() / 2.0f;
        float min1Y = box1->get_position().get_y() - rect1->get_width() / 2.0f;
        float max1Y = box1->get_position().get_y() + rect1->get_width() / 2.0f;

        float min2X = box2->get_position().get_x() - rect2->get_length() / 2.0f;
        float max2X = box2->get_position().get_x() + rect2->get_length() / 2.0f;
        float min2Y = box2->get_position().get_y() - rect2->get_width() / 2.0f;
        float max2Y = box2->get_position().get_y() + rect2->get_width() / 2.0f;

        // Check if rectangles overlap
        if (max1X < min2X || max2X < min1X || max1Y < min2Y || max2Y < min1Y)
        {
            return; // No collision
        }

        collidingBodies.insert(box1);
        collidingBodies.insert(box2);

        // Calculate overlap on each axis
        float overlapLeft = max1X - min2X;
        float overlapRight = max2X - min1X;
        float overlapTop = max1Y - min2Y;
        float overlapBottom = max2Y - min1Y;

        // Find minimum overlap and collision normal
        float minOverlap = std::min({overlapLeft, overlapRight, overlapTop, overlapBottom});
        Vector2 dist = Vector2(0, 0);
        float penetration;

        if (minOverlap == overlapLeft)
        {
            dist = Vector2(-1.0f, 0.0f); // box1 is to the left
            penetration = overlapLeft;
        }
        else if (minOverlap == overlapRight)
        {
            dist = Vector2(1.0f, 0.0f); // box1 is to the right
            penetration = overlapRight;
        }
        else if (minOverlap == overlapTop)
        {
            dist = Vector2(0.0f, -1.0f); // box1 is above
            penetration = overlapTop;
        }
        else
        {
            dist = Vector2(0.0f, 1.0f); // box1 is below
            penetration = overlapBottom;
        }

        // Separate objects based on mass
        float k_factor = box1->get_inverse_mass() / (box1->get_inverse_mass() + box2->get_inverse_mass());
        box1->set_position(box1->get_position() + dist * k_factor * penetration);
        box2->set_position(box2->get_position() - dist * (1 - k_factor) * penetration);

        // Resolve velocities
        Vector2 v1per = box1->get_velocity().projection(dist);
        v1per = box1->get_velocity() - v1per;
        Vector2 v2per = box2->get_velocity().projection(dist);
        v2per = box2->get_velocity() - v2per;

        float u1 = box1->get_velocity().cosine(dist) * box1->get_velocity().magnitude();
        float u2 = box2->get_velocity().cosine(dist) * box2->get_velocity().magnitude();

        float mf1 = (box2->get_inverse_mass() - (restitution * box1->get_inverse_mass())) / (box2->get_inverse_mass() + box1->get_inverse_mass());
        float mf2 = ((1 + restitution) * box1->get_inverse_mass()) / (box2->get_inverse_mass() + box1->get_inverse_mass());

        float v1 = mf1 * u1 + mf2 * u2;
        float v2 = v1 - restitution * (u2 - u1);

        box1->set_velocity(dist * v1 + v1per);
        box2->set_velocity(dist * v2 + v2per);
    }

    void resolveCollisionRectangleWithWall(RigidBody *box)
    {
        Rectangle *rect = dynamic_cast<Rectangle *>(box->get_shape());
        float x = box->get_position().get_x();
        float y = box->get_position().get_y();

        // Get rectangle bounds
        float minX = x - rect->get_length() / 2.0f;
        float maxX = x + rect->get_length() / 2.0f;
        float minY = y - rect->get_width() / 2.0f;
        float maxY = y + rect->get_width() / 2.0f;

        Vector2 v = box->get_velocity();

        // Right wall collision
        if (maxX >= length && v.get_x() > 0)
        {
            v.set_x(0.0f - restitution * v.get_x());
            box->set_velocity(v);
            collidingBodies.insert(box);
        }
        // Left wall collision
        else if (minX <= 0 && v.get_x() < 0)
        {
            v.set_x(0.0f - restitution * v.get_x());
            box->set_velocity(v);
            collidingBodies.insert(box);
        }

        // Top wall collision
        if (maxY >= width && v.get_y() > 0)
        {
            v.set_y(0.0f - restitution * v.get_y());
            box->set_velocity(v);
            collidingBodies.insert(box);
        }
        // Bottom wall collision
        else if (minY <= 0 && v.get_y() < 0)
        {
            v.set_y(0.0f - restitution * v.get_y());
            box->set_velocity(v);
            collidingBodies.insert(box);
        }
    }
public:
    LinearWorld(float l, float w, float e) : length(l), width(w), restitution(e) {};

    void addRigidBody(RigidBody *b)
    {
        // Vector2 acl = b->get_acceleration();
        // acl = acl + Vector2(0,98.1);
        // b->set_acceleration(acl);
        this->bodies.push_back(b);
    }

    void removeRigidBody(RigidBody *b)
    {
        for (int i = 0; i < bodies.size(); i++)
        {
            if (bodies[i] == b)
            {
                delete b;
                bodies.erase(bodies.begin() + i);
            }
        }
    }

    void update(float delta)
    {
        collidingBodies.clear();
        for (int i = 0; i < bodies.size(); i++)
        {
            bodies[i]->update(delta);
        }
        for (int i = 0; i < bodies.size(); i++)
        {
            for (int j = i + 1; j < bodies.size(); j++)
            {
                if (bodies[i]->get_shape()->type == ShapeType::Circle && bodies[j]->get_shape()->type == ShapeType::Circle)
                {
                    handleCollisionCircles(bodies[i], bodies[j]);
                }
                else if (bodies[i]->get_shape()->type == ShapeType::Circle && bodies[j]->get_shape()->type == ShapeType::Rectangle)
                {
                    handleCollisionCircleAndRectangle(bodies[i], bodies[j]);
                }
                else if (bodies[j]->get_shape()->type == ShapeType::Circle && bodies[i]->get_shape()->type == ShapeType::Rectangle)
                {
                    handleCollisionCircleAndRectangle(bodies[j], bodies[i]);
                }
                else
                {
                    handleCollisionRectangleAndRectangle(bodies[i], bodies[j]);
                }
            }
            if (bodies[i]->get_shape()->type == ShapeType::Circle)
            {
                resolveCollisionCircleWithWall(bodies[i]);
            }
            else
            {
                resolveCollisionRectangleWithWall(bodies[i]);
            }
        }
    }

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

            auto next = std::chrono::high_resolution_clock::now();
            const auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(next - prev).count();
            const float delta_s = delta / 1000.0;
            update(delta_s);
            prev = next;
            std::cout << delta << std::endl;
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