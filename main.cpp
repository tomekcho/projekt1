#include <SFML/Graphics.hpp>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"

enum class StanAplikacji { Menu, MenuWczytywania, Playing, Wyniki, Klawiszologia, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    StanAplikacji aktualnyStan = StanAplikacji::Menu;
    std::vector<WpisZapisu> listaZapisow;

    sf::Clock deltaClock;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* klawisz = event->getIf<sf::Event::KeyPressed>())
            {
                if (aktualnyStan == StanAplikacji::Menu)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.moveUp();
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.moveDown();
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            game.reset();
                            aktualnyStan = StanAplikacji::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            listaZapisow = GameState::wczytajListeZapisow();
                            std::vector<std::string> etykiety;
                            for (std::size_t i = 0; i < listaZapisow.size(); ++i)
                            {
                                etykiety.push_back(
                                    std::to_string(i + 1) + ". " +
                                    listaZapisow[i].data + " " + listaZapisow[i].godzina
                                );
                            }
                            menu.ustawPozycjeWczytywania(etykiety);
                            aktualnyStan = StanAplikacji::MenuWczytywania;
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            std::vector<WpisWyniku> listaWynikow = GameState::wczytajListeWynikow();
                            std::vector<std::string> etykietyWynikow;
                            for (std::size_t i = 0; i < listaWynikow.size(); ++i)
                            {
                                etykietyWynikow.push_back(
                                    std::to_string(i + 1) + ". " +
                                    listaWynikow[i].data + " " + listaWynikow[i].godzina +
                                    "  -  " + std::to_string(listaWynikow[i].wynik) + " pkt (" +
                                    listaWynikow[i].status + ")"
                                );
                            }
                            menu.ustawPozycjeWynikow(etykietyWynikow);
                            aktualnyStan = StanAplikacji::Wyniki;
                        }
                        else if (menu.getSelectedItem() == 3)
                        {
                            aktualnyStan = StanAplikacji::Klawiszologia;
                        }
                        else if (menu.getSelectedItem() == 4)
                        {
                            aktualnyStan = StanAplikacji::Exiting;
                        }
                    }
                }
                else if (aktualnyStan == StanAplikacji::MenuWczytywania)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.przesunWczytywanieWGore();
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.przesunWczytywanieWDol();
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        aktualnyStan = StanAplikacji::Menu;
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        int wybrany = menu.getWybranyZapis();
                        if (wybrany >= 0 && wybrany < static_cast<int>(listaZapisow.size()))
                        {
                            GameState wczytanyStan;
                            if (wczytanyStan.loadFromFile(listaZapisow[wybrany].nazwaPliku))
                            {
                                wczytanyStan.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                                game.setWynik(wczytanyStan.getWynik());
                                game.setPrzegrana(false);
                                game.setWygrana(false);
                                aktualnyStan = StanAplikacji::Playing;
                                std::cout << "Wczytano zapis: " << listaZapisow[wybrany].nazwaPliku << "\n";
                            }
                            else
                            {
                                std::cout << "BLAD: Nie udalo sie wczytac pliku " << listaZapisow[wybrany].nazwaPliku << "!\n";
                            }
                        }
                        else
                        {
                            aktualnyStan = StanAplikacji::Menu;
                        }
                    }
                }
                else if (aktualnyStan == StanAplikacji::Wyniki)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Escape ||
                        klawisz->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        aktualnyStan = StanAplikacji::Menu;
                    }
                }
                else if (aktualnyStan == StanAplikacji::Klawiszologia)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Escape ||
                        klawisz->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        aktualnyStan = StanAplikacji::Menu;
                    }
                }
                else if (aktualnyStan == StanAplikacji::Playing)
                {
                    if (klawisz->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        aktualnyStan = StanAplikacji::Menu;
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::P)
                    {
                        GameState migawka;
                        migawka.capture(game.getPaletka(), game.getPilka(), game.getBloki(), game.getWynik());
                        std::cout << "Zapisano stan gry w pamieci (migawka)!\n";
                    }
                    else if (klawisz->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameState migawka;
                        migawka.capture(game.getPaletka(), game.getPilka(), game.getBloki(), game.getWynik());
                        if (GameState::zapiszDoHistorii(migawka))
                        {
                            std::cout << "Gra zapisana do historii!\n";
                        }
                        else
                        {
                            std::cout << "BLAD: Nie udalo sie zapisac gry!\n";
                        }
                    }
                }
            }
        }

        switch (aktualnyStan)
        {
        case StanAplikacji::Menu:
        case StanAplikacji::MenuWczytywania:
        case StanAplikacji::Wyniki:
        case StanAplikacji::Klawiszologia:
            break;

        case StanAplikacji::Playing:
            game.update(dt);
            if (game.czyPrzegrana() || game.czyWygrana())
            {
                GameState::zapiszWynik(game.getWynik(), game.czyWygrana());
                aktualnyStan = StanAplikacji::Menu;
            }
            break;

        case StanAplikacji::Exiting:
            window.close();
            break;
        }

        window.clear(sf::Color(20, 20, 30));

        if (aktualnyStan == StanAplikacji::Menu)
        {
            menu.draw(window);
        }
        else if (aktualnyStan == StanAplikacji::MenuWczytywania)
        {
            menu.rysujMenuWczytywania(window);
        }
        else if (aktualnyStan == StanAplikacji::Wyniki)
        {
            menu.rysujMenuWynikow(window);
        }
        else if (aktualnyStan == StanAplikacji::Klawiszologia)
        {
            menu.rysujMenuKlawiszologii(window);
        }
        else if (aktualnyStan == StanAplikacji::Playing)
        {
            game.render(window);
        }

        window.display();
    }

    return 0;
}