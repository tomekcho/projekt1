#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include <string>
#include <vector>

class Paletka;
class Pilka;
class Stone;

struct BlockData
{
    float x;
    float y;
    int hp;
};

struct WpisZapisu
{
    std::string nazwaPliku;
    std::string data;
    std::string godzina;
    int liczbaBlokow;
};

struct WpisWyniku
{
    std::string data;
    std::string godzina;
    int wynik;
    std::string status;
};

class GameState
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int wynik = 0;

public:
    static constexpr std::size_t MAX_ZAPISOW = 5;
    static constexpr std::size_t MAX_WYNIKOW = 10;

    GameState() = default;
    GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int aktualnyWynik = 0);

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int aktualnyWynik = 0);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& bloki) const;

    std::size_t getLiczbaBlokow() const { return blocks.size(); }
    int getWynik() const { return wynik; }

    static std::vector<WpisZapisu> wczytajListeZapisow(const std::string& plikIndeksu = "zapisy.txt");
    static bool zapiszDoHistorii(const GameState& stan, const std::string& plikIndeksu = "zapisy.txt");

    static std::vector<WpisWyniku> wczytajListeWynikow(const std::string& plikWynikow = "wyniki.txt");
    static bool zapiszWynik(int wynikKoncowy, bool wygrana, const std::string& plikWynikow = "wyniki.txt");
};