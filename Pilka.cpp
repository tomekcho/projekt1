#include "Pilka.h"
#include <cmath>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
{
    x = startX;
    y = startY;
    vx = startVx;
    vy = startVy;
    radius = r;

    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move()
{
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX()
{
    vx = -vx;
}

void Pilka::bounceY()
{
    vy = -vy;
}

void Pilka::collideWalls(float width, float height)
{
    if (x - radius <= 0)
    {
        x = radius;
        bounceX();
        shape.setPosition({x, y});
    }
    else if (x + radius >= width)
    {
        x = width - radius;
        bounceX();
        shape.setPosition({x, y});
    }

    if (y - radius <= 0)
    {
        y = radius;
        bounceY();
        shape.setPosition({x, y});
    }
}

bool Pilka::collidePaddle(const Paletka& p)
{
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    bool wZakresiePoziomym = (x >= palX - palW / 2) && (x <= palX + palW / 2);
    bool dotknelaOdGory = (y + radius >= palY - palH / 2) && (y - radius < palY - palH / 2);

    if (wZakresiePoziomym && dotknelaOdGory)
    {
        vy = -std::abs(vy);
        y = (palY - palH / 2) - radius;
        shape.setPosition({x, y});
        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target)
{
    target.draw(shape);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel)
{
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

float Pilka::getX() const { return x; }
float Pilka::getY() const { return y; }
float Pilka::getVx() const { return vx; }
float Pilka::getVy() const { return vy; }
float Pilka::getRadius() const { return radius; }