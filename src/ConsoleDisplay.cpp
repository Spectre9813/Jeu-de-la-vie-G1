#include "Console.h"
#include "Config.h"
#include <iostream>
using namespace std;

void Console::drawConsole(const Grid& grid) {
    cout << "Generation : " << cptIterations << "\n";
    for (int i = 0; i < grid.getRow(); i++) {
        for (int j = 0; j < grid.getColumn(); j++) {
            cout << (grid.getCellValue(i, j) == 1 ? '#' : '.');
        }
        cout << '\n';
    }
    cout << '\n';
}

void Console::clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}