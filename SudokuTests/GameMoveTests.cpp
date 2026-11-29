#include "helpers/GameMoveTests.h"

#include <gtest/gtest.h>

#include <stdexcept>

namespace sudoku::test
{

TEST_F(GameMoveTests, SelectingACellSelectsOnlyThatCell)
{
    SelectCell(s_emptyCellIndexes.back());
    SelectCell(m_cellIndex);

    for (std::size_t cellIndex = 0; cellIndex < kCellCount; ++cellIndex)
    {
        EXPECT_EQ(m_game->IsCellSelected(cellIndex / kBoardSize, cellIndex % kBoardSize), cellIndex == m_cellIndex);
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

}
