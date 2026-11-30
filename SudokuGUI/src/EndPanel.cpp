#include "EndPanel.h"

#include "RoundedRectangle.h"
#include "Theme.h"

#include <string>
#include <string_view>

namespace sudoku::gui
{
namespace
{
std::string_view GetEndMessage(EGameState state)
{
    switch (state)
    {
    case EGameState::Won:
        return kWinMessage;
    case EGameState::Lost:
    default:
        return kLoseMessage;
    }
}
}

EndPanel::EndPanel(const sf::Font& font)
    : m_panel(CreateRoundedRectangle({kEndPanelWidth, kEndPanelHeight}, kEndPanelCornerRadius)),
      m_message(font, std::string(), kEndMessageFontSize),
      m_menuButton(font, std::string(kMenuButtonLabel), kWindowCenter + sf::Vector2f(0.f, kMenuButtonOffsetY),
                   {kMenuButtonWidth, kMenuButtonHeight})
{
    m_panel.setPosition(kWindowCenter);
    m_panel.setFillColor(kEndPanelColor);
    m_panel.setOutlineColor(kInkColor);
    m_panel.setOutlineThickness(kButtonOutlineThickness);

    m_message.setFillColor(kInkColor);
    m_message.setStyle(sf::Text::Bold);
    m_message.setPosition(kWindowCenter + sf::Vector2f(0.f, kEndMessageOffsetY));
}

void EndPanel::ShowResult(EGameState state)
{
    m_message.setString(std::string(GetEndMessage(state)));
    m_message.setOrigin(m_message.getLocalBounds().getCenter());
}

void EndPanel::HandleMouseMove(sf::Vector2f mousePosition)
{
    m_menuButton.UpdateHover(mousePosition);
}

bool EndPanel::IsMenuClicked(sf::Vector2f position) const
{
    return m_menuButton.Contains(position);
}

void EndPanel::Draw(sf::RenderTarget& target) const
{
    target.draw(m_panel);
    target.draw(m_message);
    m_menuButton.Draw(target);
}
}
