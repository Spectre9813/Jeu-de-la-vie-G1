#pragma once

#include "Cell.h"
#include "IRules.h"
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Grid {
private:
    int row, column;
    void copyToBuffer();
    vector<vector<Cell>> matrix;
    vector<vector<Cell>> buffer;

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