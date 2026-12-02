#include "SFMLDisplay.h"

#include <algorithm>
#include <stdexcept>
#include <string>

SFMLDisplay::SFMLDisplay(int width, int height, int cellSize_, int delayMs_)
    : window(sf::VideoMode({
        static_cast<unsigned int>(width  * cellSize_),
        static_cast<unsigned int>(height * cellSize_) }), "Jeu de la Vie G1"),
      cellSize(cellSize_),
      delayMs(std::clamp(delayMs_, MIN_DELAY_MS, MAX_DELAY_MS)),
      // 1 pixel de marge pour voir la grille ; au moins 1 pixel si cellSize vaut 1
      cellShape(sf::Vector2f(std::max(1.f, cellSize_ - 1.f), std::max(1.f, cellSize_ - 1.f)))
{
    if (!window.isOpen()) {
        throw std::runtime_error("Impossible de creer la fenetre SFML");
    }
    window.setFramerateLimit(60);
}

SFMLDisplay::~SFMLDisplay() {
    if (window.isOpen()) window.close();
}

void SFMLDisplay::render(const Grid& grid, int iteration) {
    handleEvents();
    if (!window.isOpen()) return;

    currentIteration = iteration;
    updateTitle();
    window.clear(sf::Color::Black);

    for (int i = 0; i < grid.getRow(); i++) {
        for (int j = 0; j < grid.getColumn(); j++) {
            const bool alive  = grid.isAlive(i, j);
            const bool locked = grid.isLocked(i, j);
            if (!alive && !locked) continue;  // fond noir : rien a dessiner

            if (locked)
                cellShape.setFillColor(alive ? sf::Color::Green : sf::Color::Blue);
            else
                cellShape.setFillColor(sf::Color::White);

            cellShape.setPosition(sf::Vector2f(
                static_cast<float>(j * cellSize),
                static_cast<float>(i * cellSize)));

            window.draw(cellShape);
        }
    }

    window.display();
    waitDelay();
}

void SFMLDisplay::waitDelay() {
    // On n'utilise pas un simple sf::sleep(delai) : la fenetre ne repondrait plus
    // (impossible de la fermer) pendant toute l'attente.
    sf::Clock clock;
    while (window.isOpen() && clock.getElapsedTime().asMilliseconds() < delayMs) {
        handleEvents();
        sf::sleep(sf::milliseconds(5));
    }
}

void SFMLDisplay::waitUntilClosed() {
    while (window.isOpen()) {
        handleEvents();
        sf::sleep(sf::milliseconds(20));
    }
}

void SFMLDisplay::handleEvents() {
    // SFML 3 : pollEvent retourne un std::optional<sf::Event>
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            switch (key->code) {
                case sf::Keyboard::Key::Escape:
                    window.close();
                    break;
                case sf::Keyboard::Key::Up:    // plus rapide
                    delayMs = std::max(MIN_DELAY_MS, delayMs - DELAY_STEP_MS);
                    updateTitle();
                    break;
                case sf::Keyboard::Key::Down:  // plus lent
                    delayMs = std::min(MAX_DELAY_MS, delayMs + DELAY_STEP_MS);
                    updateTitle();
                    break;
                default:
                    break;
            }
        }
    }
}

void SFMLDisplay::updateTitle() {
    window.setTitle("Jeu de la vie G1 - generation " + std::to_string(currentIteration) +
                    " - delai " + std::to_string(delayMs) + " ms (fleches haut/bas)");
}

bool SFMLDisplay::isOpen() const { return window.isOpen(); }