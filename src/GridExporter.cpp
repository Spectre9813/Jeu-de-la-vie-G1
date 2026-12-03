#include "GridExporter.h"

#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

GridExporter::GridExporter(const std::string& inputPath) {
    const fs::path input(inputPath);
    // "exemples/glider.txt" -> "exemples/glider_out"
    // Choix : on retire l'extension. Le sujet dit seulement <nom_du_fichier_d_entree>_out.
    outputDir = input.parent_path() / (input.stem().string() + "_out");

    std::error_code ec;
    fs::create_directories(outputDir, ec);
    if (ec) {
        throw std::runtime_error("Impossible de creer le dossier " + outputDir.string() +
                                 " : " + ec.message());
    }
    clearPreviousExports();
}

void GridExporter::clearPreviousExports() const {
    // On ne supprime que nos propres fichiers, jamais le dossier entier.
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(outputDir, ec)) {
        const std::string name = entry.path().filename().string();
        if (entry.is_regular_file() && name.rfind("iteration_", 0) == 0 &&
            entry.path().extension() == ".txt") {
            fs::remove(entry.path(), ec);
        }
    }
}

void GridExporter::exportIteration(const Grid& grid, int iteration) const {
    const fs::path filePath = outputDir / ("iteration_" + std::to_string(iteration) + ".txt");

    std::ofstream file(filePath);
    if (!file) {
        throw std::runtime_error("Impossible d'ecrire le fichier " + filePath.string());
    }
    write(grid, file);
}

void GridExporter::write(const Grid& grid, std::ostream& out) {
    const int rows = grid.getRow();
    const int cols = grid.getColumn();

    out << rows << ' ' << cols << '\n';
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Format du sujet (0/1) : un obstacle est ecrit selon son etat, vivant ou mort
            out << (grid.isAlive(r, c) ? '1' : '0');
            if (c + 1 < cols) out << ' ';
        }
        out << '\n';
    }
}