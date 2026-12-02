#pragma once
#include "CellState.h"
#include "DeadState.h"

class Cell {
private:
    const CellState* state;
public:
    Cell() : state(&DeadState::instance()) {};
    explicit Cell(const CellState* state) : state(state) {};

    const CellState& getState() const { return *state; }
    void setState(const CellState& e) { if (!isLocked()) state = &e; }
    bool isAlive() const { return state->isAlive(); }
    bool isLocked() const { return state->isLocked(); }
};