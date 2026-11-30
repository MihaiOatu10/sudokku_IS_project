#include "GameScreen.h"

#include "Theme.h"

#include "SudokuLogic/BoardConstants.h"
#include "SudokuLogic/EDifficulty.h"
#include "SudokuLogic/EGameState.h"

#include <optional>
#include <string>

namespace sudoku::gui
{
namespace
{
bool IsGameOver(const IGame& game)
{
    return game.GetState() != EGameState::InProgress;
}

std::optional<int> MapKeyToDigit(sf::Keyboard::Key key)
{
    if (key >= sf::Keyboard::Key::Num1 && key <= sf::Keyboard::Key::Num9)
    {
        return static_cast<int>(key) - static_cast<int>(sf::Keyboard::Key::Num1) + kMinValue;
    }
    if (key >= sf::Keyboard::Key::Numpad1 && key <= sf::Keyboard::Key::Numpad9)
    {
        return static_cast<int>(key) - static_cast<int>(sf::Keyboard::Key::Numpad1) + kMinValue;
    }
    return std::nullopt;
}
}

GameScreen::GameScreen(IMenu& menu, const sf::Font& font)
    : m_menu(menu), m_font(font), m_boardView(font, GetBoardTopLeft()), m_numberPad(font, GetNumberPadTopLeft()),
      m_title(font, kTitleText, kSmallTitleFontSize, kSmallTitleSpacing), m_endPanel(font)
{
    m_title.CenterAbove(GetNumberPadTopLeft(), kPadWidth, kTitlePadSpacing);
}

void GameScreen::Draw(sf::RenderTarget& target, const IGame& game) const
{
    m_boardView.Draw(target, game);
    DrawMistakes(target, game);
    m_numberPad.Draw(target);
    m_title.Draw(target);
    DrawDifficultyTitle(target, game);
    if (IsGameOver(game))
    {
        m_endPanel.Draw(target, game.GetState());
    }
}

void GameScreen::HandleMouseMove(sf::Vector2f mousePosition, const IGame& game)
{
    if (IsGameOver(game))
    {
        m_endPanel.HandleMouseMove(mousePosition);
        return;
    }
    m_numberPad.HandleMouseMove(mousePosition);
}

void GameScreen::HandleClick(sf::Vector2f mousePosition, IGame& game)
{
    if (IsGameOver(game))
    {
        HandleEndPanelClick(mousePosition);
        return;
    }
    HandleBoardClick(mousePosition, game);
}

void GameScreen::HandleKeyPress(sf::Keyboard::Key key, IGame& game)
{
    if (IsGameOver(game))
    {
        return;
    }
    if (const std::optional<int> digit = MapKeyToDigit(key))
    {
        game.EnterValue(*digit);
    }
}

void GameScreen::HandleBoardClick(sf::Vector2f mousePosition, IGame& game)
{
    if (const std::optional<CellPosition> cell = m_boardView.FindCellAt(mousePosition))
    {
        game.SelectCell(cell->row, cell->column);
        return;
    }
    if (const std::optional<int> value = m_numberPad.FindValueAt(mousePosition))
    {
        game.EnterValue(*value);
    }
}

void GameScreen::HandleEndPanelClick(sf::Vector2f mousePosition)
{
    if (m_endPanel.IsMenuClicked(mousePosition))
    {
        m_menu.ReturnToMainMenu();
    }
}

sf::Vector2f GameScreen::GetNumberPadTopLeft() const
{
    const sf::Vector2f boardTopLeft = GetBoardTopLeft();
    return {boardTopLeft.x + kBoardPixelSize + kPadBoardSpacing,
            boardTopLeft.y + (kBoardPixelSize - kPadHeight) / kHalf};
}

sf::Vector2f GameScreen::GetBoardTopLeft() const
{
    const float totalWidth = kBoardPixelSize + kPadBoardSpacing + kPadWidth;

    return {(static_cast<float>(kWindowWidth) - totalWidth) / kHalf,
            (static_cast<float>(kWindowHeight) - kBoardPixelSize) / kHalf};
}

void GameScreen::DrawDifficultyTitle(sf::RenderTarget& target, const IGame& game) const
{
    TitleText difficultyTitle(m_font, GetDifficultyName(game.GetDifficulty()), kDifficultyTitleFontSize,
                              kDifficultyTitleSpacing);
    difficultyTitle.CenterAbove(GetBoardTopLeft(), kBoardPixelSize, kDifficultyTitleBoardSpacing);
    difficultyTitle.Draw(target);
}

void GameScreen::DrawMistakes(sf::RenderTarget& target, const IGame& game) const
{
    const std::string label = std::string(kMistakesPrefix) + std::to_string(game.GetMistakeCount()) +
                              std::string(kMistakesSeparator) + std::to_string(kMaxMistakes);
    sf::Text text(m_font, label, kMistakesFontSize);
    text.setFillColor(kInkColor);

    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.getCenter().x, bounds.position.y});

    const sf::Vector2f padTopLeft = GetNumberPadTopLeft();
    text.setPosition({padTopLeft.x + kPadWidth / kHalf, padTopLeft.y + kPadHeight + kMistakesPadSpacing});
    target.draw(text);
}
}
