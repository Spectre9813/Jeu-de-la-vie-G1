# ===== Makefile - Jeu de la vie (C++20 + SFML 3) =====
#
# Arborescence attendue :
#   src/        les .cpp du programme (dont main.cpp)
#   include/    les .h / .hpp
#   tests/      les .cpp des tests unitaires (facultatif, sans main.cpp de src/)
#
# Utilisation :
#   make                        version optimisée        -> build/release/jeu_de_la_vie
#   make MODE=debug             débogage + sanitizers    -> build/debug/jeu_de_la_vie
#   make run ARGS="donnees/exemple.txt"
#   make test                   compile et lance les tests unitaires
#   make clean                  supprime build/
#   make re                     clean puis make
#   make CXX=clang++            changer de compilateur
#   make SFML_DIR=/chemin       SFML installé ailleurs que dans le système
#
# SFML : si /opt/sfml2 existe (paquet AUR sfml2 sous Arch / CachyOS), il est
# utilisé automatiquement. Sinon on prend la SFML du système (/usr, Ubuntu).

CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Iinclude -MMD -MP
LDFLAGS  :=
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system

# ----- Emplacement de SFML 3 -----
# /usr par défaut : paquet sfml (CachyOS) ou libsfml-dev (Ubuntu)
SFML_DIR ?= /usr
ifneq ($(SFML_DIR),/usr)
  CXXFLAGS += -isystem $(SFML_DIR)/include
  LDFLAGS  += -L$(SFML_DIR)/lib -Wl,-rpath,$(SFML_DIR)/lib
endif

# ----- Mode de compilation -----
MODE ?= release
ifeq ($(MODE),debug)
  CXXFLAGS += -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer
  LDFLAGS  += -fsanitize=address,undefined
else ifeq ($(MODE),release)
  CXXFLAGS += -O2
else
  $(error MODE doit valoir release ou debug, pas "$(MODE)")
endif

# ----- Fichiers -----
SRC_DIR   := src
TEST_DIR  := tests
BUILD_DIR := build/$(MODE)
TARGET    := $(BUILD_DIR)/jeu_de_la_vie
TEST_BIN  := $(BUILD_DIR)/tests_unitaires

SRCS      := $(shell find $(SRC_DIR) -name '*.cpp' 2>/dev/null)
OBJS      := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)

# Les tests réutilisent tous les objets du programme sauf celui de main()
TEST_SRCS := $(shell find $(TEST_DIR) -name '*.cpp' 2>/dev/null)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD_DIR)/%.o) \
             $(filter-out $(BUILD_DIR)/$(SRC_DIR)/main.o,$(OBJS))

DEPS      := $(OBJS:.o=.d) $(TEST_SRCS:%.cpp=$(BUILD_DIR)/%.d)

.PHONY: all run test clean re

all: $(TARGET)

# Édition de liens : les bibliothèques en fin de ligne
$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(TEST_BIN): $(TEST_OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Un .o par .cpp, rangé dans build/<mode>/ en gardant les sous-dossiers
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf build

re: clean
	$(MAKE) all

# Dépendances vers les en-têtes, générées par -MMD -MP
-include $(DEPS)