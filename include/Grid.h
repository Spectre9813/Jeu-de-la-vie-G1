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

    int getRow()    const { return row; }
    int getColumn() const { return column; }

    bool isAlive(int i, int j) const { return matrix[i][j].isAlive(); }

    const Cell& setCellState(int i, int j, const CellState& state) { matrix[i][j].setState(state); }

    void nextGeneration(const IRules& rules);

    bool isStable() const;
};