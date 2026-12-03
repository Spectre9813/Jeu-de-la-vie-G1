#include "GridLoader.h"
#include "AliveState.h"
#include "LockedState.h"

#include <fstream>
#include <stdexcept>

Grid GridLoader::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + path);
    }

    // 1) En-tete : taille de la grille
    int rows = 0;
    int cols = 0;
    if (!(file >> rows >> cols) || rows <= 0 || cols <= 0) {
        throw std::runtime_error(
            "En-tete invalide dans " + path +
            " : la premiere ligne doit contenir '<lignes> <colonnes>' (entiers > 0)");
    }
    if (rows > MAX_DIMENSION || cols > MAX_DIMENSION) {
        throw std::runtime_error("Grille trop grande dans " + path + " (maximum " +
                                 std::to_string(MAX_DIMENSION) + " x " +
                                 std::to_string(MAX_DIMENSION) + ")");
    }

    Grid grid(rows, cols);  // toutes les cellules sont mortes par defaut

    // 2) Matrice de valeurs. On lit des mots plutot que des entiers :
    //    "1.5" ou "0100" sont refuses a la bonne position.
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // ligne r + 2 dans le fichier : la ligne 1 est l'en-tete
            const std::string where = " (ligne " + std::to_string(r + 2) + " du fichier, colonne " +
                                      std::to_string(c + 1) + ")";
            std::string token;
            if (!(file >> token)) {
                throw std::runtime_error("Donnees manquantes" + where);
            }
            // 0 = morte, 1 = vivante ; bonus : 2 = obstacle mort, 3 = obstacle vivant
            if (token == "1") {
                grid.setCellState(r, c, AliveState::instance());
            } else if (token == "2") {
                grid.setCellState(r, c, LockedState::dead());
            } else if (token == "3") {
                grid.setCellState(r, c, LockedState::alive());
            } else if (token != "0") {
                throw std::runtime_error("Valeur '" + token + "' interdite" + where +
                                         " : seuls 0, 1, 2 et 3 sont acceptes");
            }
        }
    }

    // 3) Rien ne doit rester apres la matrice (hors espaces et retours a la ligne)
    file >> std::ws;
    if (!file.eof()) {
        throw std::runtime_error("Le fichier contient plus de valeurs que la taille annoncee (" +
                                 std::to_string(rows) + "x" + std::to_string(cols) + ")");
    }

    return grid;
}