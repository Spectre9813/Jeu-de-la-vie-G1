#include "Grid.h"
#include "Cell.h"
#include "IRules.h"


Grid::Grid(int row_, int column_, bool torus_) : row(row_), column(column_), torus(torus_) {
    // Cell() : cellule morte par defaut
    matrix.assign(row, std::vector<Cell>(column));
    buffer.assign(row, std::vector<Cell>(column));
}

void Grid::copyToBuffer(){
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            buffer[i][j].setState(matrix[i][j].getState());
        }
    }
}

int Grid::countAliveNeighbors(int i, int j) const {
    int nb = 0;
    for (int k = -1; k <= 1; k++) {
        for (int m = -1; m <= 1; m++) {
            if (k == 0 && m == 0) continue;
            int r = i + k;
            int c = j + m;
            if (torus) {
                // Grille torique : on revient de l'autre cote
                r = (r + row) % row;
                c = (c + column) % column;
            } else if (r < 0 || r >= row || c < 0 || c >= column) {
                continue;  // hors de la grille : ne compte pas (comme une cellule morte)
            }
            if (matrix[r][c].isAlive()) nb++;
        }
    }
    return nb;
}

void Grid::nextGeneration(const IRules& rules) {
    copyToBuffer();
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            if (matrix[i][j].isLocked()) continue;  // obstacle : etat fige

            // Appliquer les regles du jeu de la vie
            const CellState& newState = rules.nextState(matrix[i][j].getState(),
                                                        countAliveNeighbors(i, j));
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

bool Grid::operator==(const Grid& other) const {
    if (row != other.row || column != other.column) {
        return false;
    }
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            if (matrix[i][j].isAlive() != other.matrix[i][j].isAlive() ||
                matrix[i][j].isLocked() != other.matrix[i][j].isLocked()) {
                return false;
            }
        }
    }
    return true;
}
