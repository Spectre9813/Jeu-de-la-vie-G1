#pragma once

#include "AliveState.h"
#include "DeadState.h"
#include "IRules.h"
#include "CellState.h"


class ConwayRules : public IRules {
private:
    int survivalLow = 2;
    int survivalHigh = 3;
    int bornLow = 3;
    int bornHigh = 3;
public:
    ConwayRules() = default;

    void setSurvivalRange(int low, int high) {
        survivalLow = low;
        survivalHigh = high;
    }
    void setBornRange(int low, int high) {
        bornLow = low;
        bornHigh = high;
    }

    const CellState& nextState(const CellState& currentState, int aliveNeighbors) const override{
        if (currentState.isAlive()){
            if (aliveNeighbors >= survivalLow && aliveNeighbors <= survivalHigh){
                return AliveState::instance();
            } else {
                return DeadState::instance();
            }
        } else {
            if (aliveNeighbors >= bornLow && aliveNeighbors <= bornHigh) {
                return AliveState::instance();
            } else {
                return DeadState::instance();
            }
        }
    }
};