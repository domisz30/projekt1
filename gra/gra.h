#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "pilka.h"
#include "paletka.h"
#include "cegla.h"
#include "napis.h"

class gra
{
private:
    pilka pilka;
    paletka paletka;
    std::vector<cegla> cegly;

    sf::Texture tekstura;
    bool teksturaOK=false;

    napis wynik;

    int pkt=0;
    int tr=2;

public:
    gra(sf::Font& font)
        : pilka(500.f,700.f,250.f,3),
          paletka(500.f,750.f),
          wynik(font,"",{20.f,740.f},30,sf::Color::White)
    {
        teksturaOK=tekstura.loadFromFile("serce.png");
        start(2);
    }


    void start(int poziom)
    {
        tr=poziom;
        pkt=0;

        pilka.reset();
        paletka.reset();

        cegly=cegla::tworz(tr);
    }

    void aktualizuj(float dt)
    {
        pilka.ruch(dt);
        paletka.ruch(dt,1000.f);

        if(pilka.out(800.f))
            paletka.reset();

        pilka.sciana(1000.f,800.f);
        pilka.paletka(paletka.granice());

        for(auto& c:cegly)
        {
            if(!c.zniszczone())
            {
                if(pilka.granice().findIntersection(c.granice()))
                {
                    pilka.uderzenie(c.granice());

                    int przed=c.HP();

                    c.obrazenia();

                    if(przed>0 && c.zniszczone())
                        pkt+=50;
                }
            }
        }
    }

    void rysuj(sf::RenderWindow& window)
    {
        pilka.draw(window);
        paletka.draw(window);

        for(auto& c:cegly)
            c.draw(window);

        if(teksturaOK)
        {
            for(int i=0;i<pilka.HP();i++)
            {
                sf::Sprite serce(tekstura);
                serce.setScale({0.05f,0.05f});
                serce.setPosition({950.f,750.f-i*50.f});
                window.draw(serce);
            }
        }

        wynik.zmien("PUNKTY: "+std::to_string(pkt));
        wynik.poz(20.f,740.f,30);
        wynik.draw(window);
    }

    void w(sf::RenderWindow& window)
    {
        wynik.zmien("TWOJ WYNIK: "+std::to_string(pkt));
        wynik.poz(350.f,250.f,40);
        wynik.draw(window);
    }

    bool przegrana()
    {
        return pilka.HP()<=0;
    }

    bool wygrana()
    {
        for(auto& c:cegly)
        {
            if(!c.zniszczone())
                return false;
        }

        return true;
    }

    int punkty() const
    {
        return pkt;
    }
};