#include "SFMLDisplay.h"

SFMLDisplay::SFMLDisplay(int width, int height, int cellSize_)
    : window(sf::VideoMode({
                static_cast<unsigned int>(width  * cellSize_),
                static_cast<unsigned int>(height * cellSize_)
              }), "Jeu de la Vie"),
      cellSize(cellSize_),
      cellShape(sf::Vector2f(cellSize_ - 1.0f, cellSize_ - 1.0f))
{
    window.setFramerateLimit(60);
}

SFMLDisplay::~SFMLDisplay() {
    if (window.isOpen()) window.close();
}

void SFMLDisplay::render(const Grid& grid, int iteration) {
    handleEvents();
    window.clear(sf::Color::Black);
    window.setTitle("Jeu de la vie - generation " + std::to_string(iteration));
    
    for (int i = 0; i < grid.getRow(); i++) {
        for (int j = 0; j < grid.getColumn(); j++) {
            if (!grid.isAlive(i, j) && !grid.isLocked(i, j)) continue;

            if (grid.isLocked(i, j))
                cellShape.setFillColor(grid.isAlive(i, j) ? sf::Color::Green : sf::Color::Blue);
            else
                cellShape.setFillColor(sf::Color::White);

            cellShape.setPosition(sf::Vector2f(
                static_cast<float>(j * cellSize),
                static_cast<float>(i * cellSize)));

            window.draw(cellShape);
        }
    }

    window.display();
}

void SFMLDisplay::handleEvents() {
    // SFML 3 : pollEvent retourne un optional
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            if (key->code == sf::Keyboard::Key::Escape)
                window.close();
    }
}

bool SFMLDisplay::isOpen()  { return window.isOpen(); }
void SFMLDisplay::clear()   { window.clear(sf::Color::Black); }
void SFMLDisplay::display() { window.display(); }