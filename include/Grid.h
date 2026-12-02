#pragma once

#include "Cell.h"
#include "IRules.h"
#include <vector>
#include <memory>
#include <string>

class Grid {
private:
    int row, column;
    void copyToBuffer();
    std::vector<std::vector<Cell>> matrix;
    std::vector<std::vector<Cell>> buffer;

public:
    Grid(int row_, int column_);

    int getRow()    const;
    int getColumn() const;

    bool isAlive(int i, int j) const { return matrix[i][j].isAlive(); }
    bool isLocked(int i, int j) const { return matrix[i][j].isLocked(); }

    void setCellState(int i, int j, const CellState& state);

    void nextGeneration(const IRules& rules);

    bool isStable() const;
};