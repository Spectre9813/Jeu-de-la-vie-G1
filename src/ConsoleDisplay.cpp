#include "ConsoleDisplay.h"

#include <chrono>
#include <iostream>
#include <thread>

ConsoleDisplay::ConsoleDisplay(const std::string& inputPath, int delayMs_)
    : exporter(inputPath), delayMs(delayMs_ > 0 ? delayMs_ : 0) {}

void ConsoleDisplay::render(const Grid& grid, int iteration) {
    exporter.exportIteration(grid, iteration);

    std::cout << "\033[2J\033[H";  // efface le terminal (sequence ANSI)
    std::cout << "Generation : " << iteration << "\n";
    for (int i = 0; i < grid.getRow(); i++) {
        for (int j = 0; j < grid.getColumn(); j++) {
            const bool alive = grid.isAlive(i, j);
            if (grid.isLocked(i, j)) {
                std::cout << (alive ? '@' : '+');  // obstacles vivant / mort
            } else {
                std::cout << (alive ? '#' : '.');
            }
        }
        std::cout << '\n';
    }
    std::cout << '\n' << std::flush;  // tout afficher avant la pause

    if (delayMs > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
    }
}

bool ConsoleDisplay::isOpen() const {
    return true;
}
