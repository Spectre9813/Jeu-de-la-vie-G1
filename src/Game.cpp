#include "Game.h"

#include <stdexcept>
#include <utility>

Game::Game(Grid grid_, std::unique_ptr<IRules> rules_)
    : grid(std::move(grid_)), rules(std::move(rules_)) {
    if (!rules) {
        throw std::invalid_argument("Game : les regles ne peuvent pas etre nulles");
    }
}

void Game::step() {
    grid.nextGeneration(*rules);
    ++iteration;
}

void Game::run(IDisplay& display, int maxIterations) {
    display.render(grid, iteration);  // etat initial (iteration 0)

    while (iteration < maxIterations && display.isOpen()) {
        step();
        display.render(grid, iteration);

        if (grid.isStable()) {
            break;  // l'automate n'evolue plus
        }
    }
}