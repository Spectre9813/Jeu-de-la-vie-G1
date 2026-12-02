#pragma once

#include "Grid.h"
#include "IDisplay.h"
#include "IRules.h"

#include <memory>

// Orchestration du jeu : fait evoluer la grille et la transmet a l'affichage.
// La grille, les regles et l'affichage sont injectes : Game ne depend que
// d'abstractions (IRules, IDisplay), on peut changer les regles ou l'affichage
// sans modifier cette classe (principe ouvert/ferme).
class Game {
private:
    Grid grid;
    std::unique_ptr<IRules> rules;
    int iteration = 0;

public:
    Game(Grid grid_, std::unique_ptr<IRules> rules_);

    // Calcule une generation.
    void step();

    // Boucle principale : s'arrete apres maxIterations, quand la grille est stable,
    // ou quand l'affichage est ferme.
    void run(IDisplay& display, int maxIterations);

    const Grid& getGrid() const { return grid; }
    int getIteration() const { return iteration; }
};