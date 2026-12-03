#pragma once

#include "Cell.h"
#include "IRules.h"

#include <vector>

class Grid {
private:
    int row, column;
    bool torus;  // true : les bords se rejoignent (bonus) ; false : hors bordures (sujet)

    std::vector<std::vector<Cell>> matrix;  // generation courante
    std::vector<std::vector<Cell>> buffer;  // generation suivante, puis precedente apres swap

    void copyToBuffer();
    int countAliveNeighbors(int i, int j) const;

public:
    Grid(int row_, int column_, bool torus_ = false);

    int getRow()    const;
    int getColumn() const;

    bool isTorus() const { return torus; }
    void setTorus(bool torus_) { torus = torus_; }

    bool isAlive(int i, int j) const { return matrix[i][j].isAlive(); }
    bool isLocked(int i, int j) const { return matrix[i][j].isLocked(); }

    void setCellState(int i, int j, const CellState& state);

    void nextGeneration(const IRules& rules);

    // Vrai si la derniere generation calculee est identique a la precedente.
    // A appeler juste apres nextGeneration (compare matrix avec buffer).
    bool isStable() const;

    // Meme taille et, pour chaque cellule, meme etat (vivante, figee).
    bool operator==(const Grid& other) const;
};
