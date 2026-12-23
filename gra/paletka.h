#pragma once
#include <SFML/Graphics.hpp>

class paletka
{
private:
    sf::RectangleShape shape;
    float speed=500.f;
    float sz=100.f, wy=5.f;

public:
    paletka(float x, float y)
    {
        shape.setSize({sz, wy});
        shape.setOrigin({sz / 2.f, wy / 2.f});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }
    
    void draw(sf::RenderWindow& window)
    {
        window.draw(shape);
    }

    sf::FloatRect granice()
    {
        return shape.getGlobalBounds();
    }

    void ruch(float dt, float windowWidth)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            shape.move({-speed * dt, 0.f});
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            shape.move({speed * dt, 0.f});
        }

        sf::Vector2f position = shape.getPosition();

        if (position.x - sz/2.f < 0)
            shape.setPosition({sz/2.f, position.y});

        if (position.x + sz/2.f > windowWidth)
            shape.setPosition({windowWidth - sz/2.f, position.y});
    }

    void reset()
    {
        shape.setPosition({500.f,750.f});
    }
    
};