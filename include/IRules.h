#pragma once

#include "CellState.h"

class IRules {
public:
    virtual ~IRules() = default;
    virtual const CellState& nextState(const CellState& currentState, int aliveNeighbors) const = 0;
};