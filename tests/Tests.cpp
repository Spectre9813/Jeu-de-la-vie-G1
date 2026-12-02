// Tests unitaires : verifient l'etat de la grille apres n iterations.
// Compiles sans src/main.cpp (voir la cible "make test").

#include "AliveState.h"
#include "ConwayRules.h"
#include "Game.h"
#include "Grid.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

// TODO : remplacer par Grid::operator== quand il sera ajoute a Grid.
bool sameGrid(const Grid& a, const Grid& b) {
    if (a.getRow() != b.getRow() || a.getColumn() != b.getColumn()) {
        return false;
    }
    for (int r = 0; r < a.getRow(); ++r) {
        for (int c = 0; c < a.getColumn(); ++c) {
            if (a.isAlive(r, c) != b.isAlive(r, c)) return false;
        }
    }
    return true;
}

// Construit une grille a partir de lignes de '0' / '1' (plus lisible dans les tests).
Grid makeGrid(const std::vector<std::string>& lines) {
    Grid grid(static_cast<int>(lines.size()), static_cast<int>(lines[0].size()));
    for (int r = 0; r < grid.getRow(); ++r) {
        for (int c = 0; c < grid.getColumn(); ++c) {
            if (lines[r][c] == '1') grid.setCellState(r, c, AliveState::instance());
        }
    }
    return grid;
}

// Fonction demandee par le sujet : parametree par la grille attendue
// et le nombre d'iterations.
bool verify(const Grid& initial, const Grid& expected, int iterations,
            std::unique_ptr<IRules> rules) {
    Game game(initial, std::move(rules));
    for (int i = 0; i < iterations; ++i) {
        game.step();
    }
    return sameGrid(game.getGrid(), expected);
}

int failures = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]    " : "[ECHEC] ") << name << '\n';
    if (!ok) ++failures;
}

}  // namespace

int main() {
    const Grid blinkerH = makeGrid({"00000",
                                    "00000",
                                    "01110",
                                    "00000",
                                    "00000"});
    const Grid blinkerV = makeGrid({"00000",
                                    "00100",
                                    "00100",
                                    "00100",
                                    "00000"});
    const Grid block = makeGrid({"0000",
                                 "0110",
                                 "0110",
                                 "0000"});

    check(verify(blinkerH, blinkerV, 1, std::make_unique<ConwayRules>()),
          "clignotant : vertical apres 1 iteration");
    check(verify(blinkerH, blinkerH, 2, std::make_unique<ConwayRules>()),
          "clignotant : revient a l'horizontale apres 2 iterations");
    check(verify(block, block, 5, std::make_unique<ConwayRules>()),
          "bloc : inchange apres 5 iterations");

    // isStable : vrai pour le bloc, faux pour le clignotant
    Grid g = block;
    g.nextGeneration(ConwayRules());
    check(g.isStable(), "bloc : isStable() apres une generation");
    Grid h = blinkerH;
    h.nextGeneration(ConwayRules());
    check(!h.isStable(), "clignotant : pas stable");

    std::cout << (failures == 0 ? "Tous les tests passent\n" : "Des tests echouent\n");
    return failures == 0 ? 0 : 1;
}