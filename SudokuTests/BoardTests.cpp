#include "Board.h"
#include "helpers/BoardHelpers.h"

#include <gtest/gtest.h>

#include <stdexcept>

namespace sudoku::test
{

class BoardTests : public ::testing::Test
{
protected:
    Board m_board;
};

TEST_F(BoardTests, NewBoardHasAllCellsEmpty)
{
    EXPECT_EQ(CountFilledCells(m_board), 0u);
}

TEST_F(BoardTests, SetValueStoresTheValue)
{
    m_board.SetValue(2, 7, 8);
    EXPECT_EQ(m_board.GetValue(2, 7), 8);
}

TEST_F(BoardTests, ClearValueEmptiesTheCell)
{
    m_board.SetValue(2, 7, 8);
    m_board.ClearValue(2, 7);
    EXPECT_TRUE(m_board.IsEmpty(2, 7));
}

TEST_F(BoardTests, ValueOutsideOneToNineCannotBeSet)
{
    EXPECT_THROW(m_board.SetValue(0, 0, kEmptyValue), std::invalid_argument);
    EXPECT_THROW(m_board.SetValue(0, 0, kMaxValue + 1), std::invalid_argument);
}

TEST_F(BoardTests, ReadingOutsideTheBoardThrows)
{
    EXPECT_THROW(m_board.GetValue(kBoardSize, 0), std::out_of_range);
    EXPECT_THROW(m_board.GetValue(0, kBoardSize), std::out_of_range);
}

TEST_F(BoardTests, CellIndexIsSplitIntoRowAndColumn)
{
    EXPECT_EQ(GetCellRow(0), 0u);
    EXPECT_EQ(GetCellColumn(0), 0u);
    EXPECT_EQ(GetCellRow(kBoardSize + 1), 1u);
    EXPECT_EQ(GetCellColumn(kBoardSize + 1), 1u);
    EXPECT_EQ(GetCellRow(kCellCount - 1), kBoardSize - 1);
    EXPECT_EQ(GetCellColumn(kCellCount - 1), kBoardSize - 1);
}

TEST_F(BoardTests, OnlyOneToNineAreValidValues)
{
    EXPECT_TRUE(Board::IsValidValue(kMinValue));
    EXPECT_TRUE(Board::IsValidValue(kMaxValue));
    EXPECT_FALSE(Board::IsValidValue(kEmptyValue));
    EXPECT_FALSE(Board::IsValidValue(kMaxValue + 1));
}

TEST_F(BoardTests, ValueOutsideOneToNineCannotBePlaced)
{
    EXPECT_FALSE(m_board.CanPlace(0, 0, kEmptyValue));
    EXPECT_FALSE(m_board.CanPlace(0, 0, kMaxValue + 1));
}

class BoardPlacementTests : public BoardTests
{
protected:
    BoardPlacementTests()
    {
        m_board.SetValue(4, 4, 5);
    }
};

TEST_F(BoardPlacementTests, ValueInTheSameRowCannotBePlaced)
{
    EXPECT_FALSE(m_board.CanPlace(4, 0, 5));
}

TEST_F(BoardPlacementTests, ValueInTheSameColumnCannotBePlaced)
{
    EXPECT_FALSE(m_board.CanPlace(0, 4, 5));
}

TEST_F(BoardPlacementTests, ValueInTheSameBoxCannotBePlaced)
{
    EXPECT_FALSE(m_board.CanPlace(3, 3, 5));
}

TEST_F(BoardPlacementTests, ValueInAnotherRowColumnAndBoxCanBePlaced)
{
    EXPECT_TRUE(m_board.CanPlace(0, 0, 5));
}

TEST_F(BoardPlacementTests, CellHoldingTheValueCanStillPlaceIt)
{
    EXPECT_TRUE(m_board.CanPlace(4, 4, 5));
}

}
