#pragma once

#include <SFML/Graphics.hpp>
#include <stdexcept>

#include "Grid.h"
#include "IDisplay.h"

class SFMLDisplay : public IDisplay {
private:
    sf::RenderWindow   window;
    int                cellSize;
    int                delayMs;
    sf::RectangleShape cellShape;
    void handleEvents();
public:
    SFMLDisplay(int width, int height, int cellSize_, int delayMs);
    ~SFMLDisplay();

    void render(const Grid& grid, int iteration) override;
    bool isOpen() const override;
};