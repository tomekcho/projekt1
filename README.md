# Arkanoid (C++ / SFML 3)

## O grze

Projekt jest implementacją klasycznej gry zręcznościowej Arkanoid napisanej obiektowo w języku C++ z wykorzystaniem biblioteki graficznej SFML 3.1.0.

Celem gracza jest odbijanie piłki za pomocą ruchomej paletki u dołu ekranu i zniszczenie wszystkich bloków ułożonych w górnej części planszy. Zniszczenie wszystkich bloków oznacza wygraną, natomiast wypadnięcie piłki poniżej dolnej krawędzi okna kończy rozgrywkę porażką.

### Główne mechaniki gry

- Bloki o różnej liczbie punktów życia (HP): Plansza składa się z siatki 6 na 7 bloków (42 cegiełki). W zależności od wiersza bloki mają od 1 do 3 punktów życia i odpowiadające im kolory: 3 HP – niebieski (najwyższy wiersz, 6 bloków), 2 HP – żółty (dwa kolejne wiersze, 12 bloków), 1 HP – czerwony (cztery dolne wiersze, 24 bloki). Każde trafienie zmniejsza HP bloku o 1 i aktualizuje jego kolor (niebieski → żółty → czerwony → zniszczony). Punkty przyznawane są po całkowitym zniszczeniu bloku zgodnie z jego wytrzymałością początkową: 3 pkt za niebieski, 2 pkt za żółty i 1 pkt za czerwony (maksymalny wynik to 66 pkt).
- Historia zapisów i wczytywanie stanu gry: Podczas gry można zapisać jej dokładny stan (pozycję paletki, położenie i prędkość piłki, pozostałe bloki wraz z ich HP oraz aktualny wynik) klawiszem F5. Program przechowuje do 5 ostatnich zapisów w plikach `zapis_*.txt` (indeksowanych w `zapisy.txt` z datą i godziną; po przekroczeniu limitu najstarszy plik jest automatycznie usuwany), które można następnie wybrać i wczytać w podmenu Wczytaj gre.
- Historia ostatnich wyników: Po zakończeniu gry (wygrana lub przegrana) wynik wraz z datą, godziną i statusem (`Wygrana` / `Przegrana`) jest zapisywany do pliku `wyniki.txt`, który przechowuje do 10 ostatnich rezultatów i wyświetla je w menu w zakładce Wyniki.

## Menu i sterowanie

- Strzałka w górę / strzałka w dół – nawigacja po menu głównym oraz liście zapisów (Wczytaj gre).
- Enter – zatwierdzenie wybranej opcji w menu, wczytanie zaznaczonego zapisu lub powrót z ekranów Wyniki i Klawiszologia.
- A / D lub strzałka w lewo / strzałka w prawo – ruch paletki w lewo i w prawo.
- F5 – zapis aktualnego stanu gry do historii (do 5 ostatnich zapisów).
- P – zapis migawki stanu gry w pamięci (komunikat diagnostyczny w konsoli).
- ESC – w trakcie gry powrót do menu głównego; w podmenu Wczytaj gre, Wyniki i Klawiszologia powrót do menu głównego.

## Streszczenie działania programu

Głównym plikiem aplikacji jest plik `main.cpp`, który tworzy okno SFML (800 na 600, limit 60 FPS), obiekty `Menu` i `Game`, zegar `deltaClock` oraz wektor `listaZapisow`, a następnie uruchamia główną pętlę gry i zarządza stanami aplikacji (`StanAplikacji`: `Menu`, `MenuWczytywania`, `Playing`, `Wyniki`, `Klawiszologia`, `Exiting`).

W każdej iteracji pętli głównej wykonywane są trzy etapy:
1. Obsługa zdarzeń (`window.pollEvent`) – zamknięcie okna oraz reakcja na klawiaturę zależna od aktualnego stanu aplikacji (nawigacja w menu i podmenu, `Esc`, zapis `F5` / `P`).
2. Aktualizacja logiki (`game.update(dt)`) – działa w stanie `StanAplikacji::Playing`: przesuwa paletkę i piłkę, wykrywa kolizje ze ścianami, paletką i blokami, nalicza punkty za zniszczone bloki, usuwa je z planszy i sprawdza warunek zakończenia gry (`game.czyPrzegrana() || game.czyWygrana()`), po czym zapisuje wynik (`GameState::zapiszWynik`) i wraca do menu.
3. Renderowanie (`window.clear` / rysowanie / `window.display`) – rysuje ekran odpowiedni dla aktualnego stanu (`menu.draw`, `menu.rysujMenuWczytywania`, `menu.rysujMenuWynikow`, `menu.rysujMenuKlawiszologii` lub `game.render`).

## Struktura klas i opis funkcji

### Game (Game.h, Game.cpp)
Główny kontroler rozgrywki zarządzający paletką, piłką, siatką bloków, punktacją oraz stanem zakończenia gry.
- Stałe planszy: `WIDTH` (800), `HEIGHT` (600), `ILOSC_KOLUMN` (6), `ILOSC_WIERSZY` (7), `ROZMIAR_BLOKU_Y` (25), `ROZMIAR_BLOKU_X` (wyliczana z szerokości okna i odstępów 2 px).
- `Game()` i `reset()` – ustawiają paletkę, piłkę, zerują wynik oraz flagi `m_przegrana` / `m_wygrana` i generują siatkę 7×6 bloków z odpowiednim poziomem HP.
- `update(sf::Time dt)` – obsługuje sterowanie paletką, ruch piłki, kolizje ze ścianami, paletką i blokami, naliczanie punktów za zniszczone cegiełki, usuwanie zniszczonych bloków oraz wykrywanie wygranej i przegranej.
- `render(sf::RenderTarget& target)` – rysuje wszystkie aktywne bloki, paletkę i piłkę.
- Gettery i settery: `czyPrzegrana()`, `setPrzegrana(bool)`, `czyWygrana()`, `setWygrana(bool)`, `getWynik()`, `setWynik(int)`, `getPaletka()`, `getPilka()`, `getBloki()`.

### Paletka (Paletka.h, Paletka.cpp)
Reprezentuje paletkę sterowaną przez gracza (przechowuje pozycję, wymiary, prędkość i obiekt `sf::RectangleShape`).
- `Paletka(float startX, float startY, float szer, float wys, float pred)` – inicjalizuje wymiary, punkt odniesienia na środku prostokąta, pozycję oraz kolor.
- `moveLeft()` i `moveRight()` – przesuwają paletkę w lewo lub w prawo o wartość `predkosc`.
- `setPosition(sf::Vector2f pos)` – ustawia nową pozycję paletki (używane przy wczytywaniu zapisu).
- `clampToBounds(float width)` – pilnuje, aby paletka nie wyszła poza lewą i prawą krawędź okna.
- `draw(sf::RenderTarget& target)` – rysuje paletkę.
- Gettery: `getX()`, `getY()`, `getSzerokosc()`, `getWysokosc()`.

### Pilka (Pilka.h, Pilka.cpp)
Reprezentuje piłkę (pozycja, składowe prędkości `vx` i `vy`, promień oraz obiekt `sf::CircleShape`).
- `Pilka(float startX, float startY, float startVx, float startVy, float r)` – ustawia promień, środek obiektu, pozycję startową i biały kolor.
- `reset(sf::Vector2f pos, sf::Vector2f vel)` – ustawia zadaną pozycję i wektor prędkości (używane przy wczytywaniu zapisu).
- `move()` – aktualizuje współrzędne piłki na podstawie prędkości `vx` i `vy`.
- `bounceX()` i `bounceY()` – odwracają kierunek ruchu w osi X lub Y.
- `collideWalls(float width, float height)` – obsługuje odbicia od lewej, prawej i górnej krawędzi ekranu.
- `collidePaddle(const Paletka& p)` – sprawdza zderzenie z górną powierzchnią paletki i odbija piłkę w górę.
- `draw(sf::RenderTarget& target)` – rysuje piłkę.
- Gettery: `getX()`, `getY()`, `getVx()`, `getVy()`, `getRadius()`.

### Stone (Game.h, Game.cpp)
Reprezentuje pojedynczą cegiełkę na planszy; dziedziczy po `sf::RectangleShape` (definicja klasy znajduje się w `Game.h`, a inicjalizacja tablicy kolorów `m_colorLUT` w `Game.cpp`).
- `Stone(sf::Vector2f pozycjaStartowa, sf::Vector2f rozmiar, int L)` – ustawia pozycję, rozmiar, obramowanie, początkową liczbę punktów życia `L`, wartość punktową (`m_wartoscPunktowa = L`) oraz kolor.
- `trafienie()` – zmniejsza `m_punktyZycia` o 1, aktualizuje kolor i oznacza blok jako zniszczony (`m_jestZniszczony = true`), gdy HP spadnie do 0.
- `aktualizujKolor()` – dobiera kolor wypełnienia ze statycznej tablicy `m_colorLUT` na podstawie aktualnego HP.
- `draw(sf::RenderTarget& target) const` – rysuje blok, jeśli nie został zniszczony.
- `isDestroyed() const`, `getHP() const` i `getPunkty() const` – zwracają odpowiednio informację o zniszczeniu, pozostałe punkty życia oraz wartość punktową bloku.

### GameState (GameState.h, GameState.cpp)
Odpowiada za przechwytywanie, zapisywanie i odtwarzanie stanu rozgrywki oraz prowadzenie historii zapisów i wyników (korzysta ze struktur pomocniczych `BlockData`, `WpisZapisu` i `WpisWyniku` oraz limitów `MAX_ZAPISOW = 5`, `MAX_WYNIKOW = 10`).
- `capture(...)` – pobiera aktualny stan gry: pozycję paletki, położenie i prędkość piłki, niezniszczone bloki oraz bieżący wynik.
- `saveToFile(const std::string& filename) const` i `loadFromFile(const std::string& filename)` – zapisują i wczytują stan gry z pliku tekstowego z walidacją etykiet `PADDLE`, `BALL`, `BLOCKS_COUNT` i opcjonalnej linii `WYNIK` (zachowana zgodność również ze starszym `SCORE`).
- `apply(Paletka& p, Pilka& b, std::vector<Stone>& bloki) const` – odtwarza na planszy pozycję paletki, stan piłki oraz bloki o odpowiednich wymiarach i HP.
- `getLiczbaBlokow() const` i `getWynik() const` – zwracają liczbę zapisanych bloków i wczytany wynik punktowy.
- Metody statyczne historii: `wczytajListeZapisow(...)` i `zapiszDoHistorii(...)` (utrzymują plik indeksu `zapisy.txt` z nagłówkiem `NASTEPNE_ID` / zgodnym ze starszym `NEXT_ID` oraz pliki `zapis_*.txt`, usuwając najstarszy po przekroczeniu 5 zapisów), a także `wczytajListeWynikow(...)` i `zapiszWynik(...)` (zapisują do 10 ostatnich wyników w `wyniki.txt`).

### Menu (Menu.h, Menu.cpp)
Obsługuje nawigację po menu głównym oraz wyświetlanie podmenu Wczytaj gre, Wyniki i Klawiszologia (wykorzystuje `std::optional<sf::Text>` zgodnie z wymaganiami SFML 3).
- `Menu(float width, float height)` – ładuje czcionkę `arial.ttf` do pamięci (`openFromMemory`, z fallbackiem do czcionek systemowych z `C:/Windows/Fonts/`) i przygotowuje 5 opcji menu głównego (`Nowa gra`, `Wczytaj gre`, `Wyniki`, `Klawiszologia`, `Wyjscie`) oraz ekran klawiszologii.
- `moveUp()` i `moveDown()` – przesuwają podświetlenie wybranej opcji w menu głównym w górę lub w dół.
- `getSelectedItem() const` – zwraca indeks aktualnie wybranej opcji menu głównego (0–4).
- `ustawPozycjeWczytywania(...)`, `przesunWczytywanieWGore()`, `przesunWczytywanieWDol()`, `getWybranyZapis()` – obsługują listę zapisanych gier w podmenu Wczytaj gre.
- `ustawPozycjeWynikow(...)` – buduje obiekty `sf::Text` dla listy ostatnich wyników.
- `draw(...)`, `rysujMenuWczytywania(...)`, `rysujMenuWynikow(...)`, `rysujMenuKlawiszologii(...)` – rysują odpowiednio menu główne i poszczególne podmenu.