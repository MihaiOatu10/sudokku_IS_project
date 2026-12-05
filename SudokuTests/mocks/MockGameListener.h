#pragma once

#include "SudokuLogic/IGameListener.h"

#include <gmock/gmock.h>

namespace sudoku::test
{

class MockGameListener : public IGameListener
{
public:
    MOCK_METHOD(void, OnMistakeCountChanged, (std::size_t mistakeCount), (override));
    MOCK_METHOD(void, OnGameOver, (EGameState state), (override));
};

}
