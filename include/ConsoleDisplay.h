#pragma once

#include "Grid.h"
#include "IDisplay.h"

class ConsoleDisplay : public IDisplay {
public:
    ConsoleDisplay()  = default;
    ~ConsoleDisplay() = default;

    void render(const Grid& grid, int iteration) override;
    bool isOpen() const override;
    void clearConsole();
};