#pragma once

#include "Grid.h"
#include "IDisplay.h"
#include "GridExporter.h"

#include <filesystem>
#include <string>

// Mode console : exporte chaque iteration dans <fichier>_out/ (pour la correction)
// et l'affiche dans le terminal.
class ConsoleDisplay : public IDisplay {
private:
    GridExporter exporter;
    int delayMs;  // pause apres chaque affichage, pour suivre l'evolution a l'oeil

public:
    // delayMs = 0 : aucune pause (export le plus rapide possible)
    ConsoleDisplay(const std::string& inputPath, int delayMs_);
    ~ConsoleDisplay() override = default;

    void render(const Grid& grid, int iteration) override;
    bool isOpen() const override;

    const std::filesystem::path& getOutputDir() const { return exporter.getOutputDir(); }
};
