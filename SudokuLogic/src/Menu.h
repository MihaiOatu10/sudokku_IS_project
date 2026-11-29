#pragma once

#include "SudokuLogic/IMenu.h"

namespace sudoku
{

class Menu : public IMenu
{
public:
    void SelectDifficulty(EDifficulty difficulty) override;
    std::optional<EDifficulty> GetSelectedDifficulty() const override;
    bool IsPlayUnlocked() const override;

    void Play() override;
    void ReturnToMainMenu() override;
    EScreen GetCurrentScreen() const override;

    IGame* GetGame() const override;

private:
    std::optional<EDifficulty> m_selectedDifficulty;
    EScreen m_currentScreen = EScreen::MainMenu;
    std::unique_ptr<IGame> m_game;
};

}
