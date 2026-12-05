#pragma once

#include "SudokuLogic/EGameState.h"

#include <cstddef>

namespace sudoku
{

class IGameListener
{
public:
    virtual ~IGameListener() = default;

    virtual void OnMistakeCountChanged(std::size_t mistakeCount) = 0;
    virtual void OnGameOver(EGameState state) = 0;
};

}
