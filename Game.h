#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include "Paletka.h"
#include "Pilka.h"

class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;
    int m_wartoscPunktowa;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    int getHP() const
    {
        return m_punktyZycia;
    }

    int getPunkty() const
    {
        return m_wartoscPunktowa;
    }

    Stone(sf::Vector2f pozycjaStartowa, sf::Vector2f rozmiar, int L)
    {
        m_punktyZycia = L;
        m_wartoscPunktowa = L;
        m_jestZniszczony = false;

        this->setPosition(pozycjaStartowa);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        aktualizujKolor();
    }

    void trafienie()
    {
        if (m_jestZniszczony == true)
        {
        }
        else
        {
            m_punktyZycia--;
            aktualizujKolor();

            if (m_punktyZycia <= 0)
                m_jestZniszczony = true;
        }
    }

    void aktualizujKolor()
    {
        if (m_punktyZycia >= 0 && m_punktyZycia < 4)
        {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }

    bool isDestroyed() const
    {
        return m_jestZniszczony;
    }

    void draw(sf::RenderTarget& target) const
    {
        if (m_jestZniszczony == false)
        {
            target.draw(*this);
        }
    }
};

class Game
{
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_przegrana;
    bool m_wygrana;
    int m_wynik;

public:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool czyPrzegrana() const { return m_przegrana; }
    void setPrzegrana(bool przegrana) { m_przegrana = przegrana; }
    bool czyWygrana() const { return m_wygrana; }
    void setWygrana(bool wygrana) { m_wygrana = wygrana; }

    int getWynik() const { return m_wynik; }
    void setWynik(int wynik) { m_wynik = wynik; }

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }
};