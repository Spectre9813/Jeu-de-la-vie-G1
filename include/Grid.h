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

    bool getCellState(int i, int j) const { return matrix[i][j].isAlive(); }

    const Cell& setCellState(int i, int j, const CellState& state) { matrix[i][j].setState(state); }

    const vector<vector<Cell>>& getMatrix() const { return matrix; }
    const vector<vector<Cell>>& getBuffer() const { return buffer; }

    void nextGeneration(const IRules& rules);

    bool isStable() const;
};