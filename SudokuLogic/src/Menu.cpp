#include "Menu.h"

namespace sudoku
{

std::unique_ptr<IMenu> IMenu::Produce()
{
    return std::make_unique<Menu>();
}

void Menu::SelectDifficulty(EDifficulty difficulty)
{
    m_selectedDifficulty = difficulty;
}

std::optional<EDifficulty> Menu::GetSelectedDifficulty() const
{
    return m_selectedDifficulty;
}

bool Menu::IsPlayUnlocked() const
{
    return m_selectedDifficulty.has_value();
}

void Menu::Play()
{
    if (!IsPlayUnlocked() || m_currentScreen != EScreen::MainMenu)
    {
        return;
    }

    m_game = IGame::Produce(*m_selectedDifficulty);
    m_currentScreen = EScreen::Game;
}

void Menu::ReturnToMainMenu()
{
    if (m_currentScreen != EScreen::Game)
    {
        return;
    }

    m_game.reset();
    m_currentScreen = EScreen::MainMenu;
}

EScreen Menu::GetCurrentScreen() const
{
    return m_currentScreen;
}

IGame* Menu::GetGame() const
{
    return m_game.get();
}

}
