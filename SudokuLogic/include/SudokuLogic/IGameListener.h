#pragma once

#include "SudokuLogic/EGameState.h"

namespace sudoku
{

class IGameListener
{
public:
    virtual ~IGameListener() = default;

    virtual void OnGameOver(EGameState state) = 0;
};

}
