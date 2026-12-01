#pragma once

#include "Grid.h"

class Console {
public:
    Console()  = default;
    ~Console() = default;

    void drawConsole(const Grid& grid);
    void clearConsole();
};