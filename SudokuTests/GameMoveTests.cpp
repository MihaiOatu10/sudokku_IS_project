#include "helpers/GameMoveTests.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <optional>
#include <stdexcept>

namespace sudoku::test
{

TEST_F(GameMoveTests, SelectingACellSelectsOnlyThatCell)
{
    SelectCell(s_emptyCellIndexes.back());
    SelectCell(m_cellIndex);

    for (std::size_t cellIndex = 0; cellIndex < kCellCount; ++cellIndex)
    {
        EXPECT_EQ(m_game->IsCellSelected(GetCellRow(cellIndex), GetCellColumn(cellIndex)), cellIndex == m_cellIndex);
    }
}

TEST_F(GameMoveTests, SelectingACellOutsideTheBoardThrows)
{
    EXPECT_THROW(m_game->SelectCell(kBoardSize, 0), std::out_of_range);
    EXPECT_THROW(m_game->SelectCell(0, kBoardSize), std::out_of_range);
}

TEST_F(GameMoveTests, EnteringAValueWithoutASelectedCellChangesNothing)
{
    m_game->EnterValue(GetCorrectValue(m_cellIndex));

    EXPECT_EQ(GetGameValues(), GetValues(s_puzzle));
    EXPECT_EQ(m_game->GetMistakeCount(), 0u);
}

TEST_F(GameMoveTests, CorrectValueMakesTheCellCorrectWithoutAMistake)
{
    EnterValue(m_cellIndex, GetCorrectValue(m_cellIndex));

    EXPECT_EQ(GetCellState(m_cellIndex), ECellState::Correct);
    EXPECT_EQ(m_game->GetMistakeCount(), 0u);
}

TEST_F(GameMoveTests, WrongValueStaysOnTheBoardAsAMistake)
{
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));

    EXPECT_EQ(GetCellState(m_cellIndex), ECellState::Wrong);
    EXPECT_EQ(GetCellValue(m_cellIndex), GetWrongValue(m_cellIndex));
    EXPECT_EQ(m_game->GetMistakeCount(), 1u);
}

TEST_F(GameMoveTests, EnteringTheSameWrongValueAgainIsNotANewMistake)
{
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));

    EXPECT_EQ(m_game->GetMistakeCount(), 1u);
}

TEST_F(GameMoveTests, DifferentWrongValueInTheSameCellIsANewMistake)
{
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));
    EnterValue(m_cellIndex, GetOtherWrongValue(m_cellIndex));

    EXPECT_EQ(m_game->GetMistakeCount(), 2u);
}

TEST_F(GameMoveTests, ValueOutsideOneToNineIsIgnored)
{
    EnterValue(m_cellIndex, kEmptyValue);
    EnterValue(m_cellIndex, kMaxValue + 1);

    EXPECT_EQ(GetCellState(m_cellIndex), ECellState::Empty);
    EXPECT_EQ(m_game->GetMistakeCount(), 0u);
}

TEST_F(GameMoveTests, ValueOutsideOneToNineDoesNotReplaceAWrongValue)
{
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));
    EnterValue(m_cellIndex, kEmptyValue);

    EXPECT_EQ(GetCellValue(m_cellIndex), GetWrongValue(m_cellIndex));
    EXPECT_EQ(m_game->GetMistakeCount(), 1u);
}

TEST_F(GameMoveTests, WrongValueCanBeReplacedByTheCorrectOne)
{
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));
    EnterValue(m_cellIndex, GetCorrectValue(m_cellIndex));

    EXPECT_EQ(GetCellState(m_cellIndex), ECellState::Correct);
}

TEST_F(GameMoveTests, GivenCellCannotBeChanged)
{
    EnterValue(s_givenCellIndex, GetWrongValue(s_givenCellIndex));

    EXPECT_EQ(GetCellValue(s_givenCellIndex), GetCorrectValue(s_givenCellIndex));
    EXPECT_EQ(m_game->GetMistakeCount(), 0u);
}

TEST_F(GameMoveTests, CorrectCellCannotBeChanged)
{
    EnterValue(m_cellIndex, GetCorrectValue(m_cellIndex));
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));

    EXPECT_EQ(GetCellValue(m_cellIndex), GetCorrectValue(m_cellIndex));
    EXPECT_EQ(m_game->GetMistakeCount(), 0u);
}

TEST_F(GameMoveTests, GameIsLostOnlyAtTheMaximumNumberOfMistakes)
{
    for (std::size_t mistake = 0; mistake < kMaxMistakes; ++mistake)
    {
        EXPECT_EQ(m_game->GetState(), EGameState::InProgress);
        MakeMistake(mistake);
    }

    EXPECT_EQ(m_game->GetState(), EGameState::Lost);
}

TEST_F(GameMoveTests, NoValueCanBeEnteredAfterTheGameIsLost)
{
    MakeMaxMistakes();
    const std::size_t cellIndex = s_emptyCellIndexes[kMaxMistakes];

    EnterValue(cellIndex, GetCorrectValue(cellIndex));

    EXPECT_EQ(GetCellState(cellIndex), ECellState::Empty);
}

TEST_F(GameMoveTests, FillingEveryEmptyCellCorrectlyWinsTheGame)
{
    for (std::size_t cellIndex : s_emptyCellIndexes)
    {
        EXPECT_EQ(m_game->GetState(), EGameState::InProgress);
        EnterValue(cellIndex, GetCorrectValue(cellIndex));
    }

    EXPECT_EQ(m_game->GetState(), EGameState::Won);
}

class GameValueCompletionTests : public GameMoveTests
{
protected:
    void FillEmptyCellsOfTheValueExcept(std::optional<std::size_t> skippedCellIndex)
    {
        for (std::size_t cellIndex : s_emptyCellIndexes)
        {
            if (GetCorrectValue(cellIndex) == m_value && cellIndex != skippedCellIndex)
            {
                EnterValue(cellIndex, m_value);
            }
        }
    }

    std::size_t FindEmptyCellOfAnotherValue() const
    {
        return *std::ranges::find_if(s_emptyCellIndexes,
                                     [this](std::size_t cellIndex) { return GetCorrectValue(cellIndex) != m_value; });
    }

    const int m_value = GetCorrectValue(m_cellIndex);
};

TEST_F(GameValueCompletionTests, ValueWithAnEmptyCellIsNotCompletedAtStart)
{
    EXPECT_FALSE(m_game->IsValueCompleted(m_value));
}

TEST_F(GameValueCompletionTests, PlacingAValueCorrectlyInAllItsCellsCompletesOnlyThatValue)
{
    FillEmptyCellsOfTheValueExcept(std::nullopt);

    for (int value = kMinValue; value <= kMaxValue; ++value)
    {
        EXPECT_EQ(m_game->IsValueCompleted(value), value == m_value);
    }
}

TEST_F(GameValueCompletionTests, WrongPlacementOfAValueDoesNotCountTowardsCompletingIt)
{
    const std::size_t wrongCellIndex = FindEmptyCellOfAnotherValue();

    FillEmptyCellsOfTheValueExcept(m_cellIndex);
    EnterValue(wrongCellIndex, m_value);

    EXPECT_EQ(GetCellState(wrongCellIndex), ECellState::Wrong);
    EXPECT_FALSE(m_game->IsValueCompleted(m_value));
}

TEST_F(GameValueCompletionTests, CompletedValueCannotBeEnteredAgain)
{
    const std::size_t otherCellIndex = FindEmptyCellOfAnotherValue();

    FillEmptyCellsOfTheValueExcept(std::nullopt);
    EnterValue(otherCellIndex, m_value);

    EXPECT_EQ(GetCellState(otherCellIndex), ECellState::Empty);
    EXPECT_EQ(m_game->GetMistakeCount(), 0u);
}

TEST_F(GameValueCompletionTests, ValueOutsideOneToNineIsNeverCompleted)
{
    WinGame();

    EXPECT_FALSE(m_game->IsValueCompleted(kEmptyValue));
    EXPECT_FALSE(m_game->IsValueCompleted(kMaxValue + 1));
}

}
