#include "helpers/GameMoveTests.h"
#include "mocks/MockGameListener.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace sudoku::test
{

class GameListenerTests : public GameMoveTests
{
protected:
    GameListenerTests()
    {
        m_game->AddListener(&m_listener);
    }

    void ExpectMistakeCountNotifications(MockGameListener& listener, std::size_t mistakeCount)
    {
        ::testing::InSequence sequence;
        for (std::size_t count = 1; count <= mistakeCount; ++count)
        {
            EXPECT_CALL(listener, OnMistakeCountChanged(count)).Times(1);
        }
    }

    ::testing::StrictMock<MockGameListener> m_listener;
    ::testing::StrictMock<MockGameListener> m_otherListener;
};

TEST_F(GameListenerTests, WinningTheGameNotifiesWonOnce)
{
    FillEveryEmptyCellCorrectlyButTheLast();

    EXPECT_CALL(m_listener, OnGameOver(EGameState::Won)).Times(1);
    FillTheLastEmptyCellCorrectly();
}

TEST_F(GameListenerTests, LosingTheGameNotifiesLostOnce)
{
    ExpectMistakeCountNotifications(m_listener, kMaxMistakes);
    MakeMistakes(kMaxMistakes - 1);

    EXPECT_CALL(m_listener, OnGameOver(EGameState::Lost)).Times(1);
    MakeMistake(kMaxMistakes - 1);
}

TEST_F(GameListenerTests, CorrectMovesThatDoNotCompleteTheBoardNotifyNothing)
{
    FillEveryEmptyCellCorrectlyButTheLast();
}

TEST_F(GameListenerTests, EveryMistakeNotifiesTheNewMistakeCount)
{
    ExpectMistakeCountNotifications(m_listener, kMaxMistakes - 1);
    MakeMistakes(kMaxMistakes - 1);
}

TEST_F(GameListenerTests, EnteringTheSameWrongValueAgainNotifiesNothing)
{
    ExpectMistakeCountNotifications(m_listener, 1);
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));
    EnterValue(m_cellIndex, GetWrongValue(m_cellIndex));
}

TEST_F(GameListenerTests, EveryListenerIsNotifiedOfMistakes)
{
    m_game->AddListener(&m_otherListener);

    ExpectMistakeCountNotifications(m_listener, 1);
    ExpectMistakeCountNotifications(m_otherListener, 1);
    MakeMistake(0);
}

TEST_F(GameListenerTests, MovesAfterTheGameIsWonNotifyNothing)
{
    EXPECT_CALL(m_listener, OnGameOver(EGameState::Won)).Times(1);
    WinGame();
    ::testing::Mock::VerifyAndClearExpectations(&m_listener);

    MakeMaxMistakes();
    WinGame();
}

TEST_F(GameListenerTests, MovesAfterTheGameIsLostNotifyNothing)
{
    ExpectMistakeCountNotifications(m_listener, kMaxMistakes);
    EXPECT_CALL(m_listener, OnGameOver(EGameState::Lost)).Times(1);
    MakeMaxMistakes();
    ::testing::Mock::VerifyAndClearExpectations(&m_listener);

    MakeMistake(kMaxMistakes);
    WinGame();
}

TEST_F(GameListenerTests, EveryListenerIsNotified)
{
    m_game->AddListener(&m_otherListener);

    EXPECT_CALL(m_listener, OnGameOver(EGameState::Won)).Times(1);
    EXPECT_CALL(m_otherListener, OnGameOver(EGameState::Won)).Times(1);
    WinGame();
}

TEST_F(GameListenerTests, ListenerAddedTwiceIsNotifiedOnce)
{
    m_game->AddListener(&m_listener);

    EXPECT_CALL(m_listener, OnGameOver(EGameState::Won)).Times(1);
    WinGame();
}

TEST_F(GameListenerTests, NullListenerIsIgnored)
{
    m_game->AddListener(nullptr);

    EXPECT_CALL(m_listener, OnGameOver(EGameState::Won)).Times(1);
    WinGame();
}

TEST_F(GameListenerTests, RemovedListenerIsNotNotified)
{
    m_game->AddListener(&m_otherListener);
    m_game->RemoveListener(&m_listener);

    EXPECT_CALL(m_otherListener, OnGameOver(EGameState::Won)).Times(1);
    WinGame();
}

TEST_F(GameListenerTests, ListenerRemovingItselfWhenNotifiedDoesNotStopTheOthers)
{
    m_game->AddListener(&m_otherListener);

    EXPECT_CALL(m_listener, OnGameOver(EGameState::Won)).WillOnce([this](EGameState) {
        m_game->RemoveListener(&m_listener);
    });
    EXPECT_CALL(m_otherListener, OnGameOver(EGameState::Won)).Times(1);
    WinGame();
}

}
