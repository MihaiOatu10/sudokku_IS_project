#pragma once

#include "Button.h"

#include "SudokuLogic/IGame.h"

#include <SFML/Graphics.hpp>

#include <optional>
#include <utility>
#include <vector>

namespace sudoku::gui
{
class NumberPad
{
  public:
    NumberPad(const sf::Font& font, sf::Vector2f topLeft);

    void HandleMouseMove(sf::Vector2f mousePosition, const IGame& game);
    void Draw(sf::RenderTarget& target, const IGame& game) const;
    std::optional<int> FindValueAt(sf::Vector2f position, const IGame& game) const;

  private:
    std::vector<std::pair<int, Button>> m_buttons;
};
}
