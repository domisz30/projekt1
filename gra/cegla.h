#pragma once
#include <SFML/Graphics.hpp>

class cegla
{
private:
    sf::RectangleShape shape;
    float sz=90.f, wy=30.f;
    bool z=false;
    int hp;

public:
    cegla(float x, float y, int hp)
    {
        this->hp = hp;
        shape.setSize({sz, wy});
        shape.setPosition({x, y});
        kolor();
    }

    void kolor()
    {
        if(hp==1)
            shape.setFillColor(sf::Color::Red);
        else if(hp==2)
            shape.setFillColor(sf::Color(255, 165, 0));
        else if(hp==3)
            shape.setFillColor(sf::Color::Yellow);
        else if(hp==4)
            shape.setFillColor(sf::Color::Green);
        else
            shape.setFillColor(sf::Color::White);
    }

    void draw(sf::RenderWindow& window)
    {
        if(!z)
            window.draw(shape);
    }

    sf::FloatRect granice() 
    {
        return shape.getGlobalBounds();
    }

    bool zniszczone() 
    {
        return z;
    }

    void obrazenia()
    {
        hp--;

        if(hp<=0)
            z=true;
        else
            kolor();
    }

    int HP() const
    {
        return hp;
    }

    static std::vector<cegla> tworz(int tr)
    {
        std::vector<cegla> cegly;

        for(int j=0;j<tr;j++)
        {
            for(int i=0;i<10;i++)
            {
                if(j%2==1)
                    cegly.emplace_back(9.f+i*99.f,10.f+40.f*j,i%3+1);
                else if(j%3==2)
                    cegly.emplace_back(9.f+i*99.f,10.f+40.f*j,i%3+2);
                else
                    cegly.emplace_back(9.f+i*99.f,10.f+40.f*j,i%3+3);
            }
        }

        return cegly;
    }

};