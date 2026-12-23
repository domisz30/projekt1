#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class napis
{
private:
    sf::Text tekst;

public:
    napis(sf::Font& font,std::string tresc,sf::Vector2f pozycja,unsigned int rozmiar,sf::Color kolor)
        : tekst(font)
    {
        tekst.setString(tresc);
        tekst.setCharacterSize(rozmiar);
        tekst.setFillColor(kolor);
        tekst.setPosition(pozycja);
    }

    void zmien(std::string tresc)
    {
        tekst.setString(tresc);
    }

    void poz(float x, float y, int cz)
    {
        tekst.setPosition({x, y});
        tekst.setCharacterSize(cz);
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(tekst);
    }

};