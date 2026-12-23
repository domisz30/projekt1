#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class przycisk
{
private:
    sf::RectangleShape shape;
    sf::Text tekst;

public:
    przycisk(sf::Font& font,std::string napis,sf::Vector2f pozycja,sf::Vector2f rozmiar,sf::Color kolor)
        : tekst(font)
    {
        shape.setSize(rozmiar);
        shape.setPosition(pozycja);
        shape.setFillColor(kolor);
        shape.setOutlineThickness(3.f);
        shape.setOutlineColor(sf::Color::White);

        tekst.setString(napis);
        tekst.setCharacterSize(30);
        tekst.setFillColor(sf::Color::Black);

        auto bounds=tekst.getLocalBounds();

        tekst.setOrigin({
            bounds.position.x+bounds.size.x/2.f,
            bounds.position.y+bounds.size.y/2.f
        });

        tekst.setPosition({
            pozycja.x+rozmiar.x/2.f,
            pozycja.y+rozmiar.y/2.f
        });
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(shape);
        window.draw(tekst);
    }

    bool klikniety(sf::Vector2f mysz)
    {
        return shape.getGlobalBounds().contains(mysz);
    }

};