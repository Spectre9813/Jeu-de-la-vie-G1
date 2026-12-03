// Point d'entree : lit les arguments, construit les objets concrets (grille,
// regles, affichage), lance le jeu et attrape les erreurs.
// C'est le seul endroit qui connait les classes concretes : Game ne voit que
// IRules et IDisplay.

#include "Config.h"
#include "ConsoleDisplay.h"
#include "ConwayRules.h"
#include "Game.h"
#include "GridLoader.h"
#include "SFMLDisplay.h"

#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

// Taille maximale de la fenetre : la taille des cellules est reduite
// automatiquement pour que les grandes grilles tiennent a l'ecran.
constexpr int MAX_WINDOW_PX = 1000;

void printUsage(const char* program) {
    std::cout << "Usage : " << program << " <fichier> [options]\n"
              << "\n"
              << "Options :\n"
              << "  --gui              mode graphique (SFML) ; par defaut : mode console\n"
              << "  --iterations N     nombre maximal d'iterations (defaut 50)\n"
              << "  --delay MS         delai entre deux iterations en ms, dans les deux modes\n"
              << "                     (defaut 100 ; 0 = le plus vite possible)\n"
              << "  --cell-size PX     taille d'une cellule en pixels (defaut 10)\n"
              << "  --torus            grille torique : les bords se rejoignent\n"
              << "  -h, --help         affiche cette aide\n"
              << "\n"
              << "Fichier d'entree : '<lignes> <colonnes>' puis la matrice ; 0 = morte,\n"
              << "1 = vivante, 2 = obstacle mort, 3 = obstacle vivant (etat fige).\n"
              << "Mode console : chaque iteration est ecrite dans <fichier>_out/.\n"
              << "Mode graphique : fleches haut/bas pour changer le delai, Echap pour quitter.\n";
}

// Convertit un texte en entier >= minValue ; refuse "12abc", "", "-3"...
int parseInt(std::string_view text, const std::string& option, int minValue) {
    int value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc() || end != text.data() + text.size() || value < minValue) {
        throw std::invalid_argument("Valeur invalide pour " + option + " : '" +
                                    std::string(text) + "' (entier >= " +
                                    std::to_string(minValue) + " attendu)");
    }
    return value;
}

// Remplit Config a partir de argv. Leve std::invalid_argument si un argument est faux.
Config parseArguments(int argc, char* argv[]) {
    Config config;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        // Options qui attendent une valeur juste apres
        auto nextValue = [&]() -> std::string_view {
            if (i + 1 >= argc) {
                throw std::invalid_argument("L'option " + arg + " attend une valeur");
            }
            return argv[++i];
        };

        if (arg == "--gui") {
            config.graphical = true;
        } else if (arg == "--torus") {
            config.torus = true;
        } else if (arg == "--iterations") {
            config.nbIterations = parseInt(nextValue(), arg, 0);
        } else if (arg == "--delay") {
            config.updateIntervalMs = parseInt(nextValue(), arg, 0);
        } else if (arg == "--cell-size") {
            config.cellSize = parseInt(nextValue(), arg, 1);
        } else if (!arg.empty() && arg[0] == '-') {
            throw std::invalid_argument("Option inconnue : " + arg);
        } else if (config.inputPath.empty()) {
            config.inputPath = arg;
        } else {
            throw std::invalid_argument("Un seul fichier d'entree est attendu (recu aussi : " +
                                        arg + ")");
        }
    }

    if (config.inputPath.empty()) {
        throw std::invalid_argument("Aucun fichier d'entree");
    }
    return config;
}

// Sous Linux, SFML arrete brutalement le programme (std::abort, pas d'exception)
// s'il n'y a pas d'affichage X11 : il faut donc verifier AVANT de creer la fenetre.
bool hasGraphicalDisplay() {
#if defined(__linux__)
    const char* display = std::getenv("DISPLAY");
    return display != nullptr && display[0] != '\0';
#else
    return true;
#endif
}

// Essaie de creer la fenetre ; renvoie nullptr (avec un avertissement) si c'est
// impossible, pour basculer en mode console (mode degrade).
std::unique_ptr<SFMLDisplay> tryCreateGraphicalDisplay(const Grid& grid, const Config& config) {
    if (!hasGraphicalDisplay()) {
        std::cerr << "Attention : aucun affichage graphique disponible (DISPLAY absent), "
                     "passage en mode console.\n";
        return nullptr;
    }

    // Reduit les cellules si la grille est trop grande pour l'ecran
    const int largestSide = std::max(grid.getRow(), grid.getColumn());
    const int cellSize = std::clamp(MAX_WINDOW_PX / largestSide, 1, config.cellSize);

    try {
        // Attention a l'ordre : colonnes (largeur) puis lignes (hauteur)
        return std::make_unique<SFMLDisplay>(grid.getColumn(), grid.getRow(), cellSize,
                                             config.updateIntervalMs);
    } catch (const std::exception& e) {
        std::cerr << "Attention : mode graphique indisponible (" << e.what()
                  << "), passage en mode console.\n";
        return nullptr;
    }
}

void runGame(const Config& config) {
    Grid grid = GridLoader::load(config.inputPath);
    grid.setTorus(config.torus);
    Game game(std::move(grid), std::make_unique<ConwayRules>());

    if (config.graphical) {
        if (auto window = tryCreateGraphicalDisplay(game.getGrid(), config)) {
            game.run(*window, config.nbIterations);
            window->waitUntilClosed();  // laisse voir l'etat final
            return;
        }
        // sinon : on continue en mode console (mode degrade)
    }

    ConsoleDisplay console(config.inputPath, config.updateIntervalMs);
    game.run(console, config.nbIterations);
    std::cout << "Fin apres " << game.getIteration() << " iteration(s). Resultats dans "
              << console.getOutputDir().string() << "/\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    // Aide demandee : on l'affiche et on s'arrete (code de retour 0)
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return EXIT_SUCCESS;
        }
    }

    Config config;
    try {
        config = parseArguments(argc, argv);
    } catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << "\n\n";
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    try {
        runGame(config);
    } catch (const std::exception& e) {
        // Fichier introuvable ou invalide, dossier de sortie impossible a creer...
        std::cerr << "Erreur : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}