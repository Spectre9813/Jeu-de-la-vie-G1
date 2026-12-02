#pragma once

struct Config {
    int cellSize = 10;

    int updateIntervalMs = 100;

    int nbIterations = 50;

    bool uiEnabled = false;
    bool consoleEnabled = true;
};