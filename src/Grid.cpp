#include "Grid.h"
#include "Cell.h"
#include "IRules.h"
#include "AliveState.h"
#include "DeadState.h"


Grid::Grid(int row_, int column_) : row(row_), column(column_) {
    matrix.resize(row);
    for (int i = 0; i < row; i++) {
        matrix[i].resize(column);
    }
    buffer.resize(row);
    for (int i = 0; i < row; i++) {
        buffer[i].resize(column);
    }
}

void Grid::copyToBuffer(){
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            buffer[i][j].setState(matrix[i][j].getState());
        }
    }
}

void Grid::nextGeneration(const IRules& rules) {
    copyToBuffer();
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            if (matrix[i][j].isLocked()) continue;

            int nb = 0;
            for (int k = -1; k <= 1; k++)
                for (int m = -1; m <= 1; m++) {
                    if (k == 0 && m == 0) continue;
                    int r = (i + k + row)    % row;
                    int c = (j + m + column) % column;
                    if (matrix[r][c].isAlive()) nb++;
                }
            // Appliquer les règles du jeu de la vie
            const CellState& newState = rules.nextState(matrix[i][j].getState(), nb);
            buffer[i][j].setState(newState);
        }
    }
    matrix.swap(buffer);
}

int Grid::getRow() const { return row; }
int Grid::getColumn() const { return column; }

void Grid::setCellState(int i, int j, const CellState& state) {
    matrix[i][j].setState(state);
}

bool Grid::isStable() const {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            if (matrix[i][j].isAlive() != buffer[i][j].isAlive()) {
                return false;
            }
        }
    }
    return true;
}