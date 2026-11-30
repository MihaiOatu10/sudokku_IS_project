#pragma once

#include "Button.h"

#include "SudokuLogic/EGameState.h"

#include <SFML/Graphics.hpp>

namespace sudoku::gui
{
class EndPanel
{
  public:
    explicit EndPanel(const sf::Font& font);

    void ShowResult(EGameState state);
    void HandleMouseMove(sf::Vector2f mousePosition);
    bool IsMenuClicked(sf::Vector2f position) const;
    void Draw(sf::RenderTarget& target) const;

  private:
    sf::ConvexShape m_panel;
    sf::Text m_message;
    Button m_menuButton;
};
}
