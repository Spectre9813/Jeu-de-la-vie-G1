#pragma once

#include "Grid.h"

#include <filesystem>
#include <ostream>
#include <string>

// Ecrit chaque iteration dans <nom_du_fichier_d_entree>_out/iteration_<n>.txt,
// au meme format que le fichier d'entree (utilise pour la correction).
class GridExporter {
private:
    std::filesystem::path outputDir;

    // Supprime les iteration_*.txt d'une execution precedente.
    void clearPreviousExports() const;

public:
    GridExporter();
    explicit GridExporter(const std::string& inputPath);

    void exportIteration(const Grid& grid, int iteration) const;

    // Ecrit la grille dans n'importe quel flux (fichier, console, chaine pour les tests).
    static void write(const Grid& grid, std::ostream& out);

    const std::filesystem::path& getOutputDir() const { return outputDir; }
};