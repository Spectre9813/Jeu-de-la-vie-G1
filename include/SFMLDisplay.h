#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.h"

class SFMLDisplay {
private:
    sf::RenderWindow   window;
    int                cellSize;
    sf::RectangleShape cellShape;

public:
    SFMLDisplay(int width, int height, int cellSize_);
    ~SFMLDisplay();

    void drawSFMLDisplay(const Grid& grid);
    void handleEvents();
    bool isOpen();
    void clear();
    void display();
};