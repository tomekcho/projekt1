#include "Menu.h"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>

Menu::Menu(float szerokosc, float wysokosc)
    : m_szerokosc(szerokosc),
      m_wysokosc(wysokosc),
      m_czcionkaZaladowana(false),
      m_wybranyIndeks(0),
      m_wybranyIndeksZapisu(0)
{
    std::vector<std::string> sciezki = {
        "arial.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/tahoma.ttf"
    };

    for (const auto& sciezka : sciezki)
    {
        std::ifstream plik(sciezka, std::ios::binary | std::ios::ate);
        if (plik.is_open())
        {
            std::streamsize rozmiar = plik.tellg();
            if (rozmiar > 0)
            {
                plik.seekg(0, std::ios::beg);
                m_daneCzcionki.resize(static_cast<std::size_t>(rozmiar));
                if (plik.read(m_daneCzcionki.data(), rozmiar))
                {
                    if (m_czcionka.openFromMemory(m_daneCzcionki.data(), m_daneCzcionki.size()))
                    {
                        m_czcionkaZaladowana = true;
                        break;
                    }
                }
            }
        }
    }

    if (!m_czcionkaZaladowana)
    {
        std::cerr << "BLAD: Nie udalo sie zaladowac czcionki!\n";
        return;
    }

    std::vector<std::string> opcje = {"Nowa gra", "Wczytaj gre", "Wyniki", "Klawiszologia", "Wyjscie"};

    for (std::size_t i = 0; i < opcje.size(); ++i)
    {
        sf::Text pozycja(m_czcionka, opcje[i], 36);
        pozycja.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);
        pozycja.setPosition({m_szerokosc / 2.f - 80.f, m_wysokosc / (opcje.size() + 1.f) * (i + 1)});
        m_pozycjeMenu.push_back(pozycja);
    }

    m_klawiszologiaTytul.emplace(m_czcionka, "Klawiszologia:", 30);
    m_klawiszologiaTytul->setFillColor(sf::Color::Yellow);
    m_klawiszologiaTytul->setPosition({100.f, 60.f});

    std::vector<std::string> klawisze = {
        "ESC - Wyjscie z gry / Cofniecie",
        "F5 - Zapis gry",
        "D/Prawa Strzalka - Przesuwanie paletki w prawo",
        "A/Lewa Strzalka - Przesuniecie paletki w lewo"
    };

    float poczatekY = 150.f;
    float odstepY = 55.f;

    for (std::size_t i = 0; i < klawisze.size(); ++i)
    {
        sf::Text pozycja(m_czcionka, klawisze[i], 24);
        pozycja.setFillColor(sf::Color::White);
        pozycja.setPosition({100.f, poczatekY + i * odstepY});
        m_klawiszologiaPozycje.push_back(pozycja);
    }

    m_klawiszologiaPowrot.emplace(m_czcionka, "Powrot", 28);
    m_klawiszologiaPowrot->setFillColor(sf::Color::Red);
    m_klawiszologiaPowrot->setPosition({100.f, poczatekY + klawisze.size() * odstepY + 30.f});
}

void Menu::draw(sf::RenderTarget& target)
{
    for (const auto& pozycja : m_pozycjeMenu)
    {
        target.draw(pozycja);
    }
}

void Menu::moveUp()
{
    if (m_wybranyIndeks - 1 >= 0 && m_wybranyIndeks < static_cast<int>(m_pozycjeMenu.size()))
    {
        m_pozycjeMenu[m_wybranyIndeks].setFillColor(sf::Color::White);
        m_wybranyIndeks--;
        m_pozycjeMenu[m_wybranyIndeks].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown()
{
    if (m_wybranyIndeks + 1 < static_cast<int>(m_pozycjeMenu.size()))
    {
        m_pozycjeMenu[m_wybranyIndeks].setFillColor(sf::Color::White);
        m_wybranyIndeks++;
        m_pozycjeMenu[m_wybranyIndeks].setFillColor(sf::Color::Red);
    }
}

void Menu::ustawPozycjeWczytywania(const std::vector<std::string>& etykietyZapisow)
{
    m_wczytajPozycje.clear();
    m_wybranyIndeksZapisu = 0;

    if (!m_czcionkaZaladowana)
    {
        return;
    }

    std::string naglowek = etykietyZapisow.empty()
        ? "Brak zapisanych gier"
        : "Wybierz zapis:";

    m_wczytajTytul.emplace(m_czcionka, naglowek, 30);
    m_wczytajTytul->setFillColor(sf::Color::Yellow);
    m_wczytajTytul->setPosition({140.f, 50.f});

    float poczatekY = 130.f;
    float odstepY = 62.f;

    for (std::size_t i = 0; i < etykietyZapisow.size(); ++i)
    {
        sf::Text pozycja(m_czcionka, etykietyZapisow[i], 26);
        pozycja.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);
        pozycja.setPosition({140.f, poczatekY + i * odstepY});
        m_wczytajPozycje.push_back(pozycja);
    }

    sf::Text przyciskPowrot(m_czcionka, "Powrot", 28);
    przyciskPowrot.setFillColor(etykietyZapisow.empty() ? sf::Color::Red : sf::Color::White);
    float powrotY = etykietyZapisow.empty()
        ? 150.f
        : poczatekY + etykietyZapisow.size() * odstepY + 25.f;
    przyciskPowrot.setPosition({140.f, powrotY});
    m_wczytajPozycje.push_back(przyciskPowrot);
}

void Menu::rysujMenuWczytywania(sf::RenderTarget& target)
{
    if (m_wczytajTytul.has_value())
    {
        target.draw(*m_wczytajTytul);
    }
    for (const auto& pozycja : m_wczytajPozycje)
    {
        target.draw(pozycja);
    }
}

void Menu::przesunWczytywanieWGore()
{
    if (m_wybranyIndeksZapisu - 1 >= 0 && m_wybranyIndeksZapisu < static_cast<int>(m_wczytajPozycje.size()))
    {
        m_wczytajPozycje[m_wybranyIndeksZapisu].setFillColor(sf::Color::White);
        m_wybranyIndeksZapisu--;
        m_wczytajPozycje[m_wybranyIndeksZapisu].setFillColor(sf::Color::Red);
    }
}

void Menu::przesunWczytywanieWDol()
{
    if (m_wybranyIndeksZapisu + 1 < static_cast<int>(m_wczytajPozycje.size()))
    {
        m_wczytajPozycje[m_wybranyIndeksZapisu].setFillColor(sf::Color::White);
        m_wybranyIndeksZapisu++;
        m_wczytajPozycje[m_wybranyIndeksZapisu].setFillColor(sf::Color::Red);
    }
}

void Menu::ustawPozycjeWynikow(const std::vector<std::string>& etykietyWynikow)
{
    m_wynikiPozycje.clear();

    if (!m_czcionkaZaladowana)
    {
        return;
    }

    std::string naglowek = etykietyWynikow.empty()
        ? "Brak zapisanych wynikow"
        : "Wyniki zakonczonych gier:";

    m_wynikiTytul.emplace(m_czcionka, naglowek, 28);
    m_wynikiTytul->setFillColor(sf::Color::Yellow);
    m_wynikiTytul->setPosition({100.f, 35.f});

    float poczatekY = 100.f;
    float odstepY = 38.f;

    for (std::size_t i = 0; i < etykietyWynikow.size(); ++i)
    {
        sf::Text pozycja(m_czcionka, etykietyWynikow[i], 23);
        pozycja.setFillColor(sf::Color::White);
        pozycja.setPosition({100.f, poczatekY + i * odstepY});
        m_wynikiPozycje.push_back(pozycja);
    }

    m_wynikiPowrot.emplace(m_czcionka, "Powrot", 28);
    m_wynikiPowrot->setFillColor(sf::Color::Red);
    float powrotY = etykietyWynikow.empty()
        ? 140.f
        : poczatekY + etykietyWynikow.size() * odstepY + 25.f;
    m_wynikiPowrot->setPosition({100.f, powrotY});
}

void Menu::rysujMenuWynikow(sf::RenderTarget& target)
{
    if (m_wynikiTytul.has_value())
    {
        target.draw(*m_wynikiTytul);
    }
    for (const auto& pozycja : m_wynikiPozycje)
    {
        target.draw(pozycja);
    }
    if (m_wynikiPowrot.has_value())
    {
        target.draw(*m_wynikiPowrot);
    }
}

void Menu::rysujMenuKlawiszologii(sf::RenderTarget& target)
{
    if (m_klawiszologiaTytul.has_value())
    {
        target.draw(*m_klawiszologiaTytul);
    }
    for (const auto& pozycja : m_klawiszologiaPozycje)
    {
        target.draw(pozycja);
    }
    if (m_klawiszologiaPowrot.has_value())
    {
        target.draw(*m_klawiszologiaPowrot);
    }
}