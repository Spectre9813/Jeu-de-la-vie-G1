# Jeu de la vie (C++20, SFML 3)

Projet du module « Conception et programmation objet » (CESI, A2 Informatique), groupe G1.

Le programme simule le jeu de la vie de Conway à partir d'un fichier d'entrée, en mode console
(chaque itération est écrite dans un fichier) ou en mode graphique (fenêtre SFML).

## Prérequis

| Poste | Paquets |
|---|---|
| CachyOS / Arch | `sudo pacman -S base-devel sfml` (SFML 3.1) |
| Ubuntu 26.04 | `sudo apt install build-essential libsfml-dev` (SFML 3.0) |

Un compilateur C++20 (GCC ou Clang) et `make` suffisent. SFML est cherchée dans `/usr` ;
si elle est installée ailleurs : `make SFML_DIR=/chemin/vers/sfml`.

## Compilation

À lancer depuis la racine du dépôt (les commandes sont les mêmes sous bash et fish) :

```
make                  # version optimisée      -> build/release/jeu_de_la_vie
make MODE=debug       # débogage + sanitizers  -> build/debug/jeu_de_la_vie
make test             # compile et lance les tests unitaires
make clean            # supprime build/
make re               # recompile tout
make CXX=clang++      # avec Clang au lieu de GCC
```

## Lancement

```
./build/release/jeu_de_la_vie <fichier> [options]
make run ARGS="<fichier> [options]"      # compile si besoin, puis lance
```

| Option | Effet | Défaut |
|---|---|---|
| `--gui` | mode graphique (SFML) | mode console |
| `--iterations N` | nombre maximal d'itérations | 50 |
| `--delay MS` | délai entre deux itérations, dans les deux modes (`0` = le plus vite possible) | 100 |
| `--cell-size PX` | taille d'une cellule en pixels (réduite automatiquement pour les grandes grilles) | 10 |
| `--torus` | grille torique : les bords se rejoignent | désactivé |
| `-h`, `--help` | affiche l'aide | |

Exemples :

```
./build/release/jeu_de_la_vie exemples/glider.txt --iterations 10 --delay 0
./build/release/jeu_de_la_vie exemples/gosper_gun.txt --gui --delay 50 --iterations 500
./build/release/jeu_de_la_vie exemples/glider_large.txt --gui --torus
./build/release/jeu_de_la_vie exemples/obstacles.txt --gui
```

L'exécution s'arrête quand la grille n'évolue plus, quand le nombre maximal d'itérations est
atteint, ou (mode graphique) quand la fenêtre est fermée.

### Mode console

Chaque itération, y compris l'état initial (itération 0), est écrite dans
`<dossier du fichier>/<nom du fichier sans extension>_out/iteration_<n>.txt`, au même format
que le fichier d'entrée. Par exemple, `exemples/glider.txt` donne `exemples/glider_out/`.
Les fichiers d'une exécution précédente sont supprimés au démarrage.

La grille est aussi affichée dans le terminal : `#` vivante, `.` morte, `@` obstacle vivant,
`+` obstacle mort. Pour une correction rapide, utiliser `--delay 0`.

### Mode graphique

La simulation démarre à l'ouverture de la fenêtre. Le titre indique la génération et le délai.

| Touche | Action |
|---|---|
| Flèche haut / bas | accélère / ralentit (pas de 50 ms, entre 0 et 2000 ms) |
| Échap ou fermeture de la fenêtre | quitter |

Couleurs : blanc = vivante, vert = obstacle vivant, bleu = obstacle mort.
À la fin de la simulation, la fenêtre reste ouverte sur l'état final.

**Mode dégradé :** si aucun affichage graphique n'est disponible (session SSH, variable
`DISPLAY` absente) ou si la fenêtre ne peut pas être créée, le programme le signale et
continue en mode console.

## Format du fichier d'entrée

La première ligne donne le nombre de lignes et de colonnes, puis vient la matrice, valeurs
séparées par des espaces :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

`0` = morte, `1` = vivante. Bonus : `2` = obstacle mort, `3` = obstacle vivant (état figé).
Les fichiers de sortie restent en 0/1 : un obstacle y est écrit selon son état.

Un fichier invalide (en-tête incorrect, valeur interdite, données manquantes ou en trop,
grille de plus de 2000 × 2000) arrête le programme avec un message qui indique la ligne et
la colonne en cause, et un code de retour non nul.

## Exemples fournis (`exemples/`)

| Fichier | Contenu |
|---|---|
| `glider.txt` | l'exemple de l'énoncé |
| `glider_large.txt` | un planeur avec de la place pour se déplacer |
| `block.txt` | motif stable (arrêt après 1 itération) |
| `blinker.txt`, `beacon.txt` | oscillateurs de période 2 |
| `pulsar.txt` | oscillateur de période 3 |
| `gosper_gun.txt` | canon à planeurs de Gosper |
| `r_pentomino.txt` | petit motif chaotique |
| `obstacles.txt` | planeur face à un mur d'obstacles |
| `invalides/` | fichiers volontairement faux, pour tester les messages d'erreur |

## Organisation du code

```
include/   en-têtes (une classe par fichier)
src/       implémentations et main.cpp
tests/     tests unitaires (compilés sans main.cpp)
exemples/  fichiers d'entrée
```

| Classe | Rôle |
|---|---|
| `Game` | boucle de jeu ; reçoit la grille, les règles (`IRules`) et l'affichage (`IDisplay`) par injection |
| `Grid` | grille de `Cell` avec double tampon, calcul d'une génération, détection de stabilité, option torique |
| `Cell` | pointe vers son état courant |
| `CellState` | hiérarchie polymorphe : `AliveState`, `DeadState` (instances uniques) et `LockedState` (obstacle, décore un état et le fige) |
| `IRules` / `ConwayRules` | règles de calcul de l'état suivant, redéfinissables |
| `IDisplay` | interface d'affichage, implémentée par `ConsoleDisplay` (export fichiers) et `SFMLDisplay` (fenêtre) |
| `GridLoader` / `GridExporter` | lecture et validation du fichier d'entrée / écriture des itérations |
| `Config` | réglages de lancement, remplis par `main` depuis les arguments |

## Tests unitaires

`make test` lance les tests depuis la racine du dépôt. La fonction `verify(initial, attendu,
n, règles)` vérifie l'état de la grille après `n` itérations. Les tests couvrent les
oscillateurs et motifs stables, le planeur, les bordures (hors bordures et torique), les
obstacles, la détection de stabilité, la boucle de jeu (avec un faux affichage), le chargement
des fichiers valides et invalides, et l'aller-retour export → chargement.
