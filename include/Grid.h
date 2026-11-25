#pragma once

#include "Cell.h"
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Grid {
private:
    int row, column;
    void copyToBuffer();

public:
    vector<vector<unique_ptr<Cell>>> matrix;
    vector<vector<unique_ptr<Cell>>> buffer;

    explicit Grid();  //Remplir le constructeur de la grille

    [[nodiscard]] int getRow()    const { return row; }
    [[nodiscard]] int getColumn() const { return column; }

    void nextGeneration(/*Mettre les règles ici*/);

    [[nodiscard]] bool isStable() const;
};