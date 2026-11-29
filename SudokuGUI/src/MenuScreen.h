#pragma once
#include "Button.h"
#include "TitleText.h"

#include "SudokuLogic/EDifficulty.h"
#include "SudokuLogic/IMenu.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <utility>
#include <vector>

namespace sudoku::gui
{
class MenuScreen
{
  public:
    MenuScreen(IMenu& menu, const sf::Font& font);

    void HandleMouseMove(sf::Vector2f mousePosition);
    void HandleClick(sf::Vector2f mousePosition);
    void Draw(sf::RenderTarget& target) const;

  private:
    void Refresh();
    void InitializeTitle();
    void InitializeDifficultyButtons(const sf::Font& font);
    void InitializePromptText();
    float GetPlayButtonY() const;

    IMenu& m_menu;
    TitleText m_title;
    std::vector<std::pair<EDifficulty, Button>> m_difficultyButtons;
    Button m_playButton;
    sf::Text m_promptText;
};
}
