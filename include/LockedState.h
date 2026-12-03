#pragma once
#include "AliveState.h"
#include "CellState.h"
#include "DeadState.h"

// Etat "obstacle" : decore un etat vivant ou mort et le fige (bonus).
// Les cellules ne gardent qu'un pointeur vers leur etat : comme pour AliveState
// et DeadState, on fournit donc des instances uniques qui vivent tout le programme.
class LockedState : public CellState {          // heritage
    const CellState& stateLocked;               // agregation "fige", multiplicite 1

    explicit LockedState(const CellState& state) : stateLocked(state) {}

public:
    LockedState(const LockedState&) = delete;
    LockedState& operator=(const LockedState&) = delete;

    static const LockedState& alive() {
        static const LockedState inst(AliveState::instance());
        return inst;
    }
    static const LockedState& dead() {
        static const LockedState inst(DeadState::instance());
        return inst;
    }

    bool isAlive() const override { return stateLocked.isAlive(); } // delegation
    bool isLocked() const override { return true; }
};
