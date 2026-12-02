#pragma once
#include <string>
using namespace std;

struct Config {
    static const int GRID_WIDTH = 50;
    static const int GRID_HEIGHT = 50;
    static const int CELL_SIZE = 10;

    static const int UPDATE_INTERVAL_MS = 100;

    int cptIterations = 0;

    string SAVE_FILE_PATH = "";

    static const int NB_ITERATIONS = 50;

    static const int NB_IT_SAVE = 10;
};