#pragma once
#include <SFML/Graphics.hpp>
#include <string>

#include "przycisk.h"
#include "napis.h"

class menu
{
private:
    napis tytul;
    napis prz;
    napis wy;
    napis wynik;

    przycisk latwy;
    przycisk sredni;
    przycisk trudny;

    przycisk ponownie;
    przycisk m;

public:
    menu(sf::Font& font)
        : tytul(font,"ARKANOID",{325.f,100.f},70,sf::Color::White),
          prz(font,"PRZEGRANA",{300.f,150.f},70,sf::Color::White),
          wy(font,"WYGRANA",{325.f,150.f},70,sf::Color::White),
          wynik(font,"",{350.f,250.f},40,sf::Color::White),

          latwy(font,"LATWY",{375.f,300.f},{250.f,70.f},sf::Color::Green),
          sredni(font,"SREDNI",{375.f,400.f},{250.f,70.f},sf::Color::Yellow),
          trudny(font,"TRUDNY",{375.f,500.f},{250.f,70.f},sf::Color::Red),

          ponownie(font,"ZAGRAJ PONOWNIE",{350.f,350.f},{300.f,70.f},sf::Color(120,120,120)),
          m(font,"MENU GLOWNE",{350.f,450.f},{300.f,70.f},sf::Color(120,120,120))
    {
    }


    void rm(sf::RenderWindow& window)
    {
        tytul.draw(window);
        latwy.draw(window);
        sredni.draw(window);
        trudny.draw(window);
    }

    int km(sf::Vector2f mysz)
    {
        if(latwy.klikniety(mysz))
            return 2;

        if(sredni.klikniety(mysz))
            return 4;

        if(trudny.klikniety(mysz))
            return 6;

        return 0;
    }

    void koniec(sf::RenderWindow& window,bool wygrana,int pkt)
    {
        if(wygrana)
            wy.draw(window);
        else
            prz.draw(window);

        wynik.zmien("TWOJ WYNIK: "+std::to_string(pkt));
        wynik.poz(350.f,250.f,40);
        wynik.draw(window);

        ponownie.draw(window);
        m.draw(window);
    }

    int kkoniec(sf::Vector2f mysz)
    {
        if(ponownie.klikniety(mysz))
            return 1;

        if(m.klikniety(mysz))
            return 2;

        return 0;
    }
};