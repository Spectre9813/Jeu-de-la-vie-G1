#pragma once

#include <SFML/Graphics.hpp>

#include "Grid.h"
#include "IDisplay.h"

class SFMLDisplay : public IDisplay {
private:
    // Bornes et pas du delai reglable au clavier, en millisecondes
    static constexpr int MIN_DELAY_MS  = 0;
    static constexpr int MAX_DELAY_MS  = 2000;
    static constexpr int DELAY_STEP_MS = 50;

    // L'ordre de declaration est l'ordre d'initialisation : window en premier.
    sf::RenderWindow   window;
    int                cellSize;
    int                delayMs;
    sf::RectangleShape cellShape;
    int                currentIteration = 0;  // pour le titre de la fenetre

    void handleEvents();
    void updateTitle();
    void waitDelay();

public:
    SFMLDisplay(int width, int height, int cellSize_, int delayMs_);
    ~SFMLDisplay() override;

    void render(const Grid& grid, int iteration) override;
    bool isOpen() const override;

    // A appeler par main apres Game::run : garde la fenetre ouverte sur
    void waitUntilClosed();
};