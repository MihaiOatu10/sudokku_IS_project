#pragma once

#include "Board.h"
#include "IPuzzleGenerator.h"
#include "SudokuLogic/IGame.h"

#include <optional>
#include <vector>

namespace sudoku
{

class Game : public IGame
{
public:
    Game(EDifficulty difficulty, IPuzzleGenerator& puzzleGenerator);

    void AddListener(IGameListener* listener) override;
    void RemoveListener(IGameListener* listener) override;

    EDifficulty GetDifficulty() const override;
    int GetCellValue(std::size_t row, std::size_t column) const override;
    bool IsCellGiven(std::size_t row, std::size_t column) const override;
    ECellState GetCellState(std::size_t row, std::size_t column) const override;

    void SelectCell(std::size_t row, std::size_t column) override;
    bool IsCellSelected(std::size_t row, std::size_t column) const override;
    void EnterValue(int value) override;
    bool IsValueCompleted(int value) const override;

    std::size_t GetMistakeCount() const override;
    EGameState GetState() const override;

private:
    bool CanEnterValue(std::size_t row, std::size_t column, int value) const;
    void UpdateState(std::size_t row, std::size_t column);
    void EndGame(EGameState state);

    template <typename Notification>
    void NotifyListeners(Notification notify) const
    {
        const std::vector<IGameListener*> listenersToNotify = m_listeners;
        for (IGameListener* listener : listenersToNotify)
        {
            notify(*listener);
        }
    }

    std::vector<IGameListener*> m_listeners;
    EDifficulty m_difficulty;
    Board m_puzzle;
    Board m_solution;
    Board m_board;
    std::optional<std::size_t> m_selectedCellIndex;
    std::size_t m_mistakeCount = 0;
    EGameState m_state = EGameState::InProgress;
};

}
