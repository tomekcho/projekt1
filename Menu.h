#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

class Menu
{
private:
    float m_szerokosc;
    float m_wysokosc;
    bool m_czcionkaZaladowana;
    int m_wybranyIndeks;
    int m_wybranyIndeksZapisu;
    std::vector<char> m_daneCzcionki;
    sf::Font m_czcionka;
    std::vector<sf::Text> m_pozycjeMenu;
    std::optional<sf::Text> m_wczytajTytul;
    std::vector<sf::Text> m_wczytajPozycje;
    std::optional<sf::Text> m_wynikiTytul;
    std::vector<sf::Text> m_wynikiPozycje;
    std::optional<sf::Text> m_wynikiPowrot;
    std::optional<sf::Text> m_klawiszologiaTytul;
    std::vector<sf::Text> m_klawiszologiaPozycje;
    std::optional<sf::Text> m_klawiszologiaPowrot;

public:
    Menu(float szerokosc, float wysokosc);

    void draw(sf::RenderTarget& target);
    void moveUp();
    void moveDown();
    int getSelectedItem() const { return m_wybranyIndeks; }

    void ustawPozycjeWczytywania(const std::vector<std::string>& etykietyZapisow);
    void rysujMenuWczytywania(sf::RenderTarget& target);
    void przesunWczytywanieWGore();
    void przesunWczytywanieWDol();
    int getWybranyZapis() const { return m_wybranyIndeksZapisu; }

    void ustawPozycjeWynikow(const std::vector<std::string>& etykietyWynikow);
    void rysujMenuWynikow(sf::RenderTarget& target);

    void rysujMenuKlawiszologii(sf::RenderTarget& target);
};