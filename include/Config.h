#pragma once

#include <string>

// Reglages de lancement, remplis par main a partir des arguments.
// Les valeurs ci-dessous sont les valeurs par defaut.
struct Config {
    std::string inputPath;           // fichier d'entree (obligatoire)

    bool graphical = false;          // false : mode console (export), true : fenetre SFML
    int nbIterations = 50;           // nombre maximal d'iterations
    int updateIntervalMs = 100;      // delai entre deux iterations (mode graphique)
    int cellSize = 10;               // taille d'une cellule en pixels (mode graphique)
};