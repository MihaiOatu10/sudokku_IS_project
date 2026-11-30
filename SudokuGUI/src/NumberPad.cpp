#include "NumberPad.h"

#include "Theme.h"

#include "SudokuLogic/BoardConstants.h"

#include <ranges>
#include <string>
#include <utility>

namespace sudoku::gui
{

namespace
{
auto GetVisibleButtons(auto& buttons, const IGame& game)
{
    return buttons | std::views::filter([&game](const auto& entry) { return !game.IsValueCompleted(entry.first); });
}
}

NumberPad::NumberPad(const sf::Font& font, sf::Vector2f topLeft)
{
    const sf::Vector2f buttonSize{kPadButtonSize, kPadButtonSize};
    const float step = kPadButtonSize + kPadButtonSpacing;
    const float halfSize = kPadButtonSize / kHalf;

    for (int value = kMinValue; value <= kMaxValue; ++value)
    {
        const int index = value - kMinValue;
        const int row = index / kPadColumns;
        const int column = index % kPadColumns;
        const sf::Vector2f position{topLeft.x + (static_cast<float>(column) * step) + halfSize,
                                    topLeft.y + (static_cast<float>(row) * step) + halfSize};
        m_buttons.emplace_back(value, Button(font, std::to_string(value), position, buttonSize));
    }
}

void NumberPad::HandleMouseMove(sf::Vector2f mousePosition, const IGame& game)
{
    for (auto& [value, button] : GetVisibleButtons(m_buttons, game))
    {
        button.UpdateHover(mousePosition);
    }
}

std::optional<int> NumberPad::FindValueAt(sf::Vector2f position, const IGame& game) const
{
    for (const auto& [value, button] : GetVisibleButtons(m_buttons, game))
    {
        if (button.Contains(position))
        {
            return value;
        }
    }
    return std::nullopt;
}

void NumberPad::Draw(sf::RenderTarget& target, const IGame& game) const
{
    for (const auto& [value, button] : GetVisibleButtons(m_buttons, game))
    {
        button.Draw(target);
    }
}
}
