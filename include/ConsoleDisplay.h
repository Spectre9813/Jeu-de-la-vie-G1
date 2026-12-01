#pragma once

#include "Grid.h"

class ConsoleDisplay {
public:
    ConsoleDisplay()  = default;
    ~ConsoleDisplay() = default;

    void drawConsole(const Grid& grid);
    void clearConsole();
};