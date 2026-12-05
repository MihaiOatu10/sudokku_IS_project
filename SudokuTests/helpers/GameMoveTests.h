#pragma once

#include "PuzzleGenerator.h"
#include "helpers/BoardHelpers.h"
#include "helpers/GameCreationTests.h"

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

namespace sudoku::test
{

class GameMoveTests : public GameCreationTests
{
protected:
    static void SetUpTestSuite()
    {
        s_puzzle = PuzzleGenerator(kSeed).Generate(kDifficulty);
        s_solution = GetSolution(s_puzzle);

        std::vector<std::size_t> emptyCellIndexes;
        for (std::size_t cellIndex = 0; cellIndex < kCellCount; ++cellIndex)
        {
            if (s_puzzle.IsEmpty(GetCellRow(cellIndex), GetCellColumn(cellIndex)))
            {
                emptyCellIndexes.push_back(cellIndex);
            }
            else
            {
                s_givenCellIndex = cellIndex;
            }
        }
        s_emptyCellIndexes = emptyCellIndexes;
    }

    static int GetCorrectValue(std::size_t cellIndex)
    {
        return s_solution.GetValue(GetCellRow(cellIndex), GetCellColumn(cellIndex));
    }

    static int GetWrongValue(std::size_t cellIndex)
    {
        return GetCorrectValue(cellIndex) % kMaxValue + kMinValue;
    }

    static int GetOtherWrongValue(std::size_t cellIndex)
    {
        return (GetCorrectValue(cellIndex) + 1) % kMaxValue + kMinValue;
    }

    void SelectCell(std::size_t cellIndex)
    {
        m_game->SelectCell(GetCellRow(cellIndex), GetCellColumn(cellIndex));
    }

    void EnterValue(std::size_t cellIndex, int value)
    {
        SelectCell(cellIndex);
        m_game->EnterValue(value);
    }

    void MakeMistake(std::size_t mistake)
    {
        EnterValue(s_emptyCellIndexes[mistake], GetWrongValue(s_emptyCellIndexes[mistake]));
    }

    void MakeMistakes(std::size_t mistakeCount)
    {
        for (std::size_t mistake = 0; mistake < mistakeCount; ++mistake)
        {
            MakeMistake(mistake);
        }
    }

    void MakeMaxMistakes()
    {
        MakeMistakes(kMaxMistakes);
    }

    void FillEveryEmptyCellCorrectlyButTheLast()
    {
        for (std::size_t emptyCell = 0; emptyCell + 1 < s_emptyCellIndexes.size(); ++emptyCell)
        {
            EnterValue(s_emptyCellIndexes[emptyCell], GetCorrectValue(s_emptyCellIndexes[emptyCell]));
        }
    }

    void FillTheLastEmptyCellCorrectly()
    {
        EnterValue(s_emptyCellIndexes.back(), GetCorrectValue(s_emptyCellIndexes.back()));
    }

    void WinGame()
    {
        FillEveryEmptyCellCorrectlyButTheLast();
        FillTheLastEmptyCellCorrectly();
    }

    int GetCellValue(std::size_t cellIndex) const
    {
        return m_game->GetCellValue(GetCellRow(cellIndex), GetCellColumn(cellIndex));
    }

    ECellState GetCellState(std::size_t cellIndex) const
    {
        return m_game->GetCellState(GetCellRow(cellIndex), GetCellColumn(cellIndex));
    }

    std::array<int, kCellCount> GetGameValues() const
    {
        std::array<int, kCellCount> values{};
        for (std::size_t cellIndex = 0; cellIndex < kCellCount; ++cellIndex)
        {
            values[cellIndex] = GetCellValue(cellIndex);
        }
        return values;
    }

    static inline Board s_puzzle;
    static inline Board s_solution;
    static inline std::vector<std::size_t> s_emptyCellIndexes;
    static inline std::size_t s_givenCellIndex = 0;

    std::unique_ptr<IGame> m_game = CreateGame(s_puzzle);
    const std::size_t m_cellIndex = s_emptyCellIndexes.front();
};

}
