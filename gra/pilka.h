#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

class pilka
{
private:
    sf::CircleShape shape;
    sf::Vector2f speed;
    float pr=10.f;
    int hp;

    bool cz=false;
    sf::Clock z;

public:
    pilka(float x, float y, float sp, int hpp)
    {
        shape.setRadius(pr);
        shape.setOrigin({pr, pr});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
        hp=hpp;
        speed={sp,-sp};
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(shape);
    }
    
    sf::Vector2f pozycja() 
    {
        return shape.getPosition();
    }

    sf::FloatRect granice() 
    {
        return shape.getGlobalBounds();
    }
    
    void ruch(float dt)
    {
        shape.move(speed * dt);
    }

    int HP() const
    {
        return hp;
    }

    void sciana(float sz, float wy)
    {
        auto p=shape.getPosition();

        if(p.x-pr<0)
        {
            shape.setPosition({pr, p.y});
            speed.x=-speed.x;
        }
        if(p.x+pr>sz)
        {
            shape.setPosition({sz-pr, p.y});
            speed.x=-speed.x;
        }
        if(p.y-pr<0)
        {
            shape.setPosition({p.x, pr});
            speed.y=-speed.y;
        }
    }

    void uderzenie(sf::FloatRect krawedz)
    {
        auto styk=shape.getGlobalBounds().findIntersection(krawedz);

        if (styk)
        {
            if (styk->size.x<styk->size.y)
            {
                speed.x=-speed.x;
            }
            else
            {
                speed.y=-speed.y;
            }
        }
    }

    void paletka(sf::FloatRect krawedz)
    {
        auto styk=shape.getGlobalBounds().findIntersection(krawedz);

        if(styk && speed.y>0)
        {
            float srodek=krawedz.position.x+krawedz.size.x/2.f;
            float roznica=shape.getPosition().x-srodek;
            float procent=roznica/(krawedz.size.x/2.f);
            if(procent<-1.f)
                procent=-1.f;
            if(procent>1.f)
                procent=1.f;
            speed.x=procent*500.f;
            speed.y=-250.f;
            auto pos=shape.getPosition();
            shape.setPosition({pos.x,krawedz.position.y-pr});
        }
    }

    bool out(float wy)
    {
        if (!cz)
        {
            auto p=shape.getPosition();

            if(p.y - pr > wy)
            {
                shape.setPosition({500.f, 700.f});
                speed={0.f, 0.f};
                z.restart();
                cz=true;
                hp--;
                return true;
            }
            return false;
        }
        else
        {
            if(z.getElapsedTime().asSeconds()>=1.f)
            {
            speed={250.f, -200.f};
            cz=false;
            }
            return false;
        }
    }

    void reset()
    {
        hp=3;
        shape.setPosition({500.f,700.f});
        speed={250.f,-250.f};
    }

};