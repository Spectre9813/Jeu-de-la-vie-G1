#pragma once

#include "AliveState.h"
#include "DeadState.h"
#include "IRules.h"
#include "CellState.h"


class ConwayRules : public IRules {
private:
    int SURVIVAL_LOW = 2;
    int SURVIVAL_HIGH = 3;
    int BORN_LOW = 3;
    int BORN_HIGH = 3;
public:
    ConwayRules() = default;

    void setSurvivalRange(int low, int high) {
        SURVIVAL_LOW = low;
        SURVIVAL_HIGH = high;
    }
    void setBornRange(int low, int high) {
        BORN_LOW = low;
        BORN_HIGH = high;
    }

    const CellState& nextState(const CellState& currentState, int aliveNeighbors) const override{
        if (currentState.isAlive()){
            if (aliveNeighbors >= SURVIVAL_LOW && aliveNeighbors <= SURVIVAL_HIGH){
                return AliveState::instance();
            } else {
                return DeadState::instance();
            }
        } else {
            if (aliveNeighbors >= BORN_LOW && aliveNeighbors <= BORN_HIGH) {
                return AliveState::instance();
            } else {
                return DeadState::instance();
            }
        }
    };
};