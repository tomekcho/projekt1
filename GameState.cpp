#include "GameState.h"
#include "Game.h"
#include <cstddef>
#include <cstdio>
#include <ctime>
#include <fstream>

namespace
{
    void pobierzAktualnyCzas(std::string& tekstDaty, std::string& tekstGodziny)
    {
        std::time_t teraz = std::time(nullptr);
        std::tm* czasLokalny = std::localtime(&teraz);
        char buforDaty[16] = "0000-00-00";
        char buforGodziny[16] = "00:00:00";

        if (czasLokalny != nullptr)
        {
            std::strftime(buforDaty, sizeof(buforDaty), "%Y-%m-%d", czasLokalny);
            std::strftime(buforGodziny, sizeof(buforGodziny), "%H:%M:%S", czasLokalny);
        }

        tekstDaty = buforDaty;
        tekstGodziny = buforGodziny;
    }

    bool wczytajPlikIndeksu(const std::string& plikIndeksu, int& nastepneId, std::vector<WpisZapisu>& wpisy)
    {
        nastepneId = 1;
        wpisy.clear();

        std::ifstream plik(plikIndeksu);
        if (!plik.is_open())
        {
            return false;
        }

        std::string naglowek;
        if (!(plik >> naglowek >> nastepneId) || (naglowek != "NASTEPNE_ID" && naglowek != "NEXT_ID") || nastepneId < 1)
        {
            nastepneId = 1;
            return false;
        }

        WpisZapisu wpis;
        while (plik >> wpis.nazwaPliku >> wpis.data >> wpis.godzina >> wpis.liczbaBlokow)
        {
            wpisy.push_back(wpis);
        }

        return true;
    }
}

GameState::GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int aktualnyWynik)
{
    capture(paletka, pilka, bloki, aktualnyWynik);
}

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int aktualnyWynik)
{
    paddlePosition = {paletka.getX(), paletka.getY()};
    ballPosition = {pilka.getX(), pilka.getY()};
    ballVelocity = {pilka.getVx(), pilka.getVy()};
    wynik = aktualnyWynik;

    blocks.clear();
    blocks.reserve(bloki.size());

    for (const auto& blok : bloki)
    {
        if (!blok.isDestroyed())
        {
            sf::Vector2f pozycja = blok.getPosition();
            blocks.push_back({pozycja.x, pozycja.y, blok.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& blok : blocks)
    {
        file << blok.x << " " << blok.y << " " << blok.hp << "\n";
    }

    file << "WYNIK " << wynik << "\n";

    file.close();
    return !file.fail();
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE")
    {
        return false;
    }

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL")
    {
        return false;
    }

    int liczbaBlokow = 0;
    if (!(file >> label >> liczbaBlokow) || label != "BLOCKS_COUNT" || liczbaBlokow < 0)
    {
        return false;
    }

    blocks.clear();
    blocks.reserve(static_cast<std::size_t>(liczbaBlokow));

    for (int i = 0; i < liczbaBlokow; ++i)
    {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp))
        {
            return false;
        }
        blocks.push_back({x, y, hp});
    }

    wynik = 0;
    int wczytanyWynik = 0;
    if (file >> label >> wczytanyWynik && (label == "WYNIK" || label == "SCORE") && wczytanyWynik >= 0)
    {
        wynik = wczytanyWynik;
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& bloki) const
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    bloki.clear();
    bloki.reserve(blocks.size());

    sf::Vector2f rozmiar(Game::ROZMIAR_BLOKU_X, Game::ROZMIAR_BLOKU_Y);
    for (const auto& dane : blocks)
    {
        if (dane.hp > 0)
        {
            bloki.emplace_back(sf::Vector2f(dane.x, dane.y), rozmiar, dane.hp);
        }
    }
}

std::vector<WpisZapisu> GameState::wczytajListeZapisow(const std::string& plikIndeksu)
{
    int nastepneId = 1;
    std::vector<WpisZapisu> wczytaneWpisy;
    wczytajPlikIndeksu(plikIndeksu, nastepneId, wczytaneWpisy);

    std::vector<WpisZapisu> istniejace;
    for (const auto& wpis : wczytaneWpisy)
    {
        std::ifstream plikTestowy(wpis.nazwaPliku);
        if (plikTestowy.is_open())
        {
            istniejace.push_back(wpis);
        }
    }

    return istniejace;
}

bool GameState::zapiszDoHistorii(const GameState& stan, const std::string& plikIndeksu)
{
    int nastepneId = 1;
    std::vector<WpisZapisu> wpisy;
    wczytajPlikIndeksu(plikIndeksu, nastepneId, wpisy);

    std::string nowaNazwaPliku = "zapis_" + std::to_string(nastepneId) + ".txt";
    if (!stan.saveToFile(nowaNazwaPliku))
    {
        return false;
    }

    std::string tekstDaty, tekstGodziny;
    pobierzAktualnyCzas(tekstDaty, tekstGodziny);

    WpisZapisu nowyWpis{
        nowaNazwaPliku,
        tekstDaty,
        tekstGodziny,
        static_cast<int>(stan.getLiczbaBlokow())
    };

    wpisy.insert(wpisy.begin(), nowyWpis);

    while (wpisy.size() > MAX_ZAPISOW)
    {
        std::remove(wpisy.back().nazwaPliku.c_str());
        wpisy.pop_back();
    }

    std::ofstream plikWyjsciowy(plikIndeksu);
    if (!plikWyjsciowy.is_open())
    {
        return false;
    }

    plikWyjsciowy << "NASTEPNE_ID " << (nastepneId + 1) << "\n";
    for (const auto& wpis : wpisy)
    {
        plikWyjsciowy << wpis.nazwaPliku << " " << wpis.data << " "
                      << wpis.godzina << " " << wpis.liczbaBlokow << "\n";
    }

    plikWyjsciowy.close();
    return !plikWyjsciowy.fail();
}

std::vector<WpisWyniku> GameState::wczytajListeWynikow(const std::string& plikWynikow)
{
    std::vector<WpisWyniku> wpisy;
    std::ifstream plik(plikWynikow);
    if (!plik.is_open())
    {
        return wpisy;
    }

    WpisWyniku wpis;
    while (plik >> wpis.data >> wpis.godzina >> wpis.wynik >> wpis.status)
    {
        wpisy.push_back(wpis);
    }

    return wpisy;
}

bool GameState::zapiszWynik(int wynikKoncowy, bool wygrana, const std::string& plikWynikow)
{
    std::vector<WpisWyniku> wpisy = wczytajListeWynikow(plikWynikow);

    std::string tekstDaty, tekstGodziny;
    pobierzAktualnyCzas(tekstDaty, tekstGodziny);

    WpisWyniku nowyWpis{
        tekstDaty,
        tekstGodziny,
        wynikKoncowy,
        wygrana ? "Wygrana" : "Przegrana"
    };

    wpisy.insert(wpisy.begin(), nowyWpis);

    if (wpisy.size() > MAX_WYNIKOW)
    {
        wpisy.resize(MAX_WYNIKOW);
    }

    std::ofstream plikWyjsciowy(plikWynikow);
    if (!plikWyjsciowy.is_open())
    {
        return false;
    }

    for (const auto& wpis : wpisy)
    {
        plikWyjsciowy << wpis.data << " " << wpis.godzina << " "
                      << wpis.wynik << " " << wpis.status << "\n";
    }

    plikWyjsciowy.close();
    return !plikWyjsciowy.fail();
}