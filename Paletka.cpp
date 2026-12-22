#include "Paletka.h"

Paletka::Paletka(float startX, float startY, float szer, float wys, float pred)
{
    x = startX;
    y = startY;
    szerokosc = szer;
    wysokosc = wys;
    predkosc = pred;

    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2, wysokosc / 2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Blue);
}

void Paletka::moveLeft()
{
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight()
{
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width)
{
    if (x - szerokosc / 2 < 0)
    {
        x = szerokosc / 2;
    }
    else if (x + szerokosc / 2 > width)
    {
        x = width - szerokosc / 2;
    }
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target)
{
    target.draw(shape);
}

void Paletka::setPosition(sf::Vector2f pos)
{
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

float Paletka::getX() const { return x; }
float Paletka::getY() const { return y; }
float Paletka::getSzerokosc() const { return szerokosc; }
float Paletka::getWysokosc() const { return wysokosc; }
