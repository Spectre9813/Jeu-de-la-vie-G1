#pragma once

#include "Grid.h"

#include <string>

// Lit et valide le fichier d'entree ; leve std::runtime_error avec un message clair.
class GridLoader {
public:
    // Limite pour eviter d'allouer une grille geante sur un en-tete errone.
    // (a deplacer dans Config si vous centralisez les constantes)
    static constexpr int MAX_DIMENSION = 2000;

    static Grid load(const std::string& path);
};