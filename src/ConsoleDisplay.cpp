#include "ConsoleDisplay.h"
#include "GridExporter.h"
#include "Config.h"
#include <iostream>
using namespace std;

ConsoleDisplay::ConsoleDisplay(const std::string& inputPath) : exporter(inputPath) {}

void ConsoleDisplay::render(const Grid& grid, int iteration){
    cout << "\033[2J\033[H";

    if (iteration < Config::NB_IT_SAVE) {
        exporter.exportIteration(grid, iteration);
    }
    
    cout << "Generation : " << iteration << "\n";
    for (int i = 0; i < grid.getRow(); i++) {
        for (int j = 0; j < grid.getColumn(); j++) {
            cout << (grid.isAlive(i, j) ? '#' : '.');
        }
        cout << '\n';
    }
    cout << '\n';
}

bool ConsoleDisplay::isOpen() const {
    return true;
}