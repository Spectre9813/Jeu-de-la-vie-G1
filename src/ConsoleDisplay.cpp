#include "ConsoleDisplay.h"
#include <iostream>
using namespace std;

void ConsoleDisplay::render(const Grid& grid, int iteration){
    clearConsole();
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

void ConsoleDisplay::clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}