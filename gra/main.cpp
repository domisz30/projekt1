#include <SFML/Graphics.hpp>

#include "gra.h"
#include "menu.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({1000,800}),"Arkanoid");
    window.setFramerateLimit(60);

    sf::Font font;

    if(!font.openFromFile("arial.ttf"))
        return -1;

    gra gra(font);
    menu menu(font);

    sf::Clock zegar;

    int ekran=0;
    int poziom=2;

    while(window.isOpen())
    {
        while(auto event=window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
                window.close();

            if(const auto* klik=event->getIf<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2f mysz={
                    static_cast<float>(klik->position.x),
                    static_cast<float>(klik->position.y)
                };

                if(ekran==0)
                {
                    int wybor=menu.km(mysz);

                    if(wybor!=0)
                    {
                        poziom=wybor;
                        gra.start(poziom);
                        ekran=1;
                    }
                }
                else if(ekran==2 || ekran==3)
                {
                    int wybor=menu.kkoniec(mysz);

                    if(wybor==1)
                    {
                        gra.start(poziom);
                        ekran=1;
                    }
                    else if(wybor==2)
                    {
                        ekran=0;
                    }
                }
            }
        }

        float dt=zegar.restart().asSeconds();

        sf::Vector2i pmysz=sf::Mouse::getPosition(window);

        sf::Vector2f mysz={
            static_cast<float>(pmysz.x),
            static_cast<float>(pmysz.y)
        };

        window.clear(sf::Color::Black);

        if(ekran==0)
        {
            menu.rm(window);
        }
        else if(ekran==1)
        {
            gra.aktualizuj(dt);
            gra.rysuj(window);

            if(gra.przegrana())
                ekran=2;
            else if(gra.wygrana())
                ekran=3;
        }
        else if(ekran==2)
        {
            menu.koniec(window,false,gra.punkty());
        }
        else if(ekran==3)
        {
            menu.koniec(window,true,gra.punkty());
        }

        window.display();
    }

    return 0;
}

