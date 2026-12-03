// Tests unitaires : verifient l'etat de la grille apres n iterations.
// Compiles sans src/main.cpp et lances depuis la racine du depot ("make test").

#include "AliveState.h"
#include "ConwayRules.h"
#include "Game.h"
#include "Grid.h"
#include "GridExporter.h"
#include "GridLoader.h"
#include "IDisplay.h"
#include "LockedState.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// Construit une grille a partir de lignes lisibles :
// '.' morte, '#' vivante, '+' obstacle mort, '@' obstacle vivant.
Grid makeGrid(const std::vector<std::string>& lines, bool torus = false) {
    Grid grid(static_cast<int>(lines.size()), static_cast<int>(lines[0].size()), torus);
    for (int r = 0; r < grid.getRow(); ++r) {
        for (int c = 0; c < grid.getColumn(); ++c) {
            switch (lines[r][c]) {
                case '#': grid.setCellState(r, c, AliveState::instance()); break;
                case '+': grid.setCellState(r, c, LockedState::dead());    break;
                case '@': grid.setCellState(r, c, LockedState::alive());   break;
                default:  break;  // '.' : morte (etat par defaut)
            }
        }
    }
    return grid;
}

// Fonction demandee par le sujet : parametree par la grille attendue
// et le nombre d'iterations.
bool verify(const Grid& initial, const Grid& expected, int iterations,
            std::unique_ptr<IRules> rules = std::make_unique<ConwayRules>()) {
    Game game(initial, std::move(rules));
    for (int i = 0; i < iterations; ++i) {
        game.step();
    }
    return game.getGrid() == expected;
}

// Vrai si le chargement de ce fichier leve bien une exception
bool loadFails(const std::string& path) {
    try {
        GridLoader::load(path);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

// Faux affichage : compte les appels, pour tester Game::run sans fenetre ni fichier
class FakeDisplay : public IDisplay {
public:
    int renders = 0;
    int lastIteration = -1;
    int closeAfter = -1;  // simule la fermeture de la fenetre apres N affichages

    void render(const Grid&, int iteration) override {
        ++renders;
        lastIteration = iteration;
    }
    bool isOpen() const override { return closeAfter < 0 || renders < closeAfter; }
};

int failures = 0;

void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[OK]    " : "[ECHEC] ") << name << '\n';
    if (!ok) ++failures;
}

// ----- Regles de base -----

void testOscillatorsAndStillLifes() {
    const Grid blinkerH = makeGrid({".....",
                                    ".....",
                                    ".###.",
                                    ".....",
                                    "....."});
    const Grid blinkerV = makeGrid({".....",
                                    "..#..",
                                    "..#..",
                                    "..#..",
                                    "....."});
    const Grid block = makeGrid({"....",
                                 ".##.",
                                 ".##.",
                                 "...."});

    check(verify(blinkerH, blinkerV, 1), "clignotant : vertical apres 1 iteration");
    check(verify(blinkerH, blinkerH, 2), "clignotant : revient a l'horizontale apres 2 iterations");
    check(verify(block, block, 5), "bloc : inchange apres 5 iterations");
}

void testGlider() {
    const Grid start = makeGrid({"..#...",
                                 "...#..",
                                 ".###..",
                                 "......",
                                 "......",
                                 "......"});
    const Grid after4 = makeGrid({"......",
                                  "...#..",
                                  "....#.",
                                  "..###.",
                                  "......",
                                  "......"});
    check(verify(start, after4, 4), "planeur : decale d'une case en diagonale apres 4 iterations");
}

void testIsolatedCellDies() {
    check(verify(makeGrid({"...", ".#.", "..."}), makeGrid({"...", "...", "..."}), 1),
          "cellule isolee : meurt (moins de 2 voisines)");
}

// ----- Bordures : hors bordures (sujet) ou torique (bonus) -----

void testBorders() {
    const Grid edgeBlinker = makeGrid({".###.",
                                       ".....",
                                       ".....",
                                       ".....",
                                       "....."});
    // Hors bordures : la ligne au-dessus n'existe pas, il ne nait qu'une cellule en dessous
    check(verify(edgeBlinker, makeGrid({"..#..",
                                        "..#..",
                                        ".....",
                                        ".....",
                                        "....."}), 1),
          "hors bordures : rien ne nait de l'autre cote de la grille");

    // Torique : la cellule du dessus nait sur la derniere ligne
    check(verify(makeGrid({".###.",
                           ".....",
                           ".....",
                           ".....",
                           "....."}, true),
                 makeGrid({"..#..",
                           "..#..",
                           ".....",
                           ".....",
                           "..#.."}, true), 1),
          "torique : les bords se rejoignent");

    // Sur un tore 5x5, un planeur (periode 4, decalage 1,1) revient a sa place en 20 iterations
    const Grid glider = makeGrid({"..#..",
                                  "...#.",
                                  ".###.",
                                  ".....",
                                  "....."}, true);
    check(verify(glider, glider, 20), "torique : le planeur fait le tour en 20 iterations");
}

// ----- Obstacles (bonus) -----

void testObstacles() {
    // Un obstacle vivant isole devrait mourir, mais il est fige
    check(verify(makeGrid({"...", ".@.", "..."}), makeGrid({"...", ".@.", "..."}), 3),
          "obstacle vivant : reste vivant");

    // Un obstacle mort avec 3 voisines vivantes devrait naitre, mais il est fige
    const Grid start = makeGrid({".....",
                                 "..+..",
                                 ".###.",
                                 ".....",
                                 "....."});
    const Grid after1 = makeGrid({".....",
                                  "..+..",
                                  "..#..",
                                  "..#..",
                                  "....."});
    check(verify(start, after1, 1), "obstacle mort : ne nait pas malgre 3 voisines");
}

// ----- Stabilite et boucle de jeu -----

void testStability() {
    Grid block = makeGrid({"....", ".##.", ".##.", "...."});
    block.nextGeneration(ConwayRules());
    check(block.isStable(), "isStable : vrai pour le bloc");

    Grid blinker = makeGrid({".....", ".....", ".###.", ".....", "....."});
    blinker.nextGeneration(ConwayRules());
    check(!blinker.isStable(), "isStable : faux pour le clignotant");
}

void testGameRun() {
    {
        Game game(makeGrid({"....", ".##.", ".##.", "...."}), std::make_unique<ConwayRules>());
        FakeDisplay display;
        game.run(display, 50);
        check(game.getIteration() == 1 && display.renders == 2,
              "Game::run : s'arrete des que la grille est stable");
    }
    {
        Game game(makeGrid({".....", ".....", ".###.", ".....", "....."}),
                  std::make_unique<ConwayRules>());
        FakeDisplay display;
        game.run(display, 7);
        check(game.getIteration() == 7 && display.renders == 8 && display.lastIteration == 7,
              "Game::run : s'arrete au nombre maximal d'iterations");
    }
    {
        Game game(makeGrid({".....", ".....", ".###.", ".....", "....."}),
                  std::make_unique<ConwayRules>());
        FakeDisplay display;
        display.closeAfter = 3;
        game.run(display, 50);
        check(display.renders == 3, "Game::run : s'arrete quand l'affichage est ferme");
    }
}

// ----- Fichiers -----

void testLoader() {
    const Grid loaded = GridLoader::load("exemples/glider.txt");
    const Grid expected = makeGrid({"..#.......",
                                    "...#......",
                                    ".###......",
                                    "..........",
                                    ".........."});
    check(loaded == expected, "chargement : exemple de l'enonce");

    for (const char* name : {"entete_invalide", "taille_nulle", "valeur_interdite",
                             "donnees_manquantes", "trop_de_valeurs", "trop_grande"}) {
        check(loadFails(std::string("exemples/invalides/") + name + ".txt"),
              std::string("chargement : ") + name + " leve une exception");
    }
    check(loadFails("exemples/fichier_qui_n_existe_pas.txt"),
          "chargement : fichier absent leve une exception");
}

void testExportRoundTrip() {
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / "jeu_de_la_vie_tests";
    fs::create_directories(dir);
    const fs::path input = dir / "aller_retour.txt";
    std::ofstream(input) << "1 1\n0\n";  // le fichier d'entree doit juste exister

    const Grid grid = makeGrid({"#..#", ".##.", "#..."});
    GridExporter exporter(input.string());
    exporter.exportIteration(grid, 0);
    const Grid reloaded = GridLoader::load((exporter.getOutputDir() / "iteration_0.txt").string());
    check(reloaded == grid, "export puis chargement : meme grille");

    fs::remove_all(dir);
}

}  // namespace

int main() {
    testOscillatorsAndStillLifes();
    testGlider();
    testIsolatedCellDies();
    testBorders();
    testObstacles();
    testStability();
    testGameRun();
    testLoader();
    testExportRoundTrip();

    std::cout << (failures == 0 ? "Tous les tests passent\n"
                                : std::to_string(failures) + " test(s) en echec\n");
    return failures == 0 ? 0 : 1;
}
