#pragma once

#include "Grid.h"

// Interface d'affichage : Game ne connait que cette abstraction,
// ce qui decouple la logique du jeu de la GUI (principe d'inversion des dependances).
// Implementations prevues : ConsoleDisplay (export fichiers) et SFMLDisplay (fenetre).
class IDisplay {
public:
    virtual ~IDisplay() = default;

    // Affiche (ou exporte) l'etat de la grille pour l'iteration donnee.
    // SFMLDisplay : traiter ici les evenements de la fenetre et attendre le delai
    // entre deux iterations, sinon la fenetre se fige et la simulation va trop vite.
    virtual void render(const Grid& grid, int iteration) = 0;

    // Faux quand l'utilisateur a ferme la fenetre (toujours vrai en console).
    virtual bool isOpen() const = 0;
};