#include "Game.h"
#include <algorithm>
#include <iostream>

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 350.f, 4.f, 3.f, 8.f),
      m_przegrana(false),
      m_wygrana(false),
      m_wynik(0)
{
    reset();
}

void Game::reset()
{
    m_przegrana = false;
    m_wygrana = false;
    m_wynik = 0;
    m_paletka = Paletka(400.f, 550.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(400.f, 350.f, 4.f, 3.f, 8.f);
    m_bloki.clear();

    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float pozX = x * (ROZMIAR_BLOKU_X + 2.f);
            float pozY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(pozX, pozY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt)
{
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka))
    {
        std::cout << "HIT PADDLE\n";
    }

    sf::FloatRect granicePilki(
        {m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()},
        {m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f}
    );

    for (auto& blok : m_bloki)
    {
        if (!blok.isDestroyed() && granicePilki.findIntersection(blok.getGlobalBounds()))
        {
            blok.trafienie();
            if (blok.isDestroyed())
            {
                m_wynik += blok.getPunkty();
            }
            m_pilka.bounceY();
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT)
    {
        std::cout << "MISS! KONIEC GRY. Wynik: " << m_wynik << "\n";
        m_przegrana = true;
        m_wygrana = false;
    }
    else if (m_bloki.empty())
    {
        std::cout << "WYGRANA! KONIEC GRY. Wynik: " << m_wynik << "\n";
        m_wygrana = true;
        m_przegrana = false;
    }
}

void Game::render(sf::RenderTarget& target)
{
    for (const auto& blok : m_bloki)
    {
        blok.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
}