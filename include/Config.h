#pragma once
#include <string>

using namespace std;

struct Config {
    int CELL_SIZE = 10;

    int UPDATE_INTERVAL_MS = 100;

    int cptIterations = 0;

    string SAVE_FILE_PATH = "";

    int NB_ITERATIONS = 50;

    int NB_IT_SAVE = 10;
};