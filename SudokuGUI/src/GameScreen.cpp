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

std::optional<int> MapKeyToDigit(sf::Keyboard::Key key, sf::Keyboard::Key firstDigitKey)
{
    const int distanceFromFirstDigit = static_cast<int>(key) - static_cast<int>(firstDigitKey);
    if (distanceFromFirstDigit >= 0 && distanceFromFirstDigit <= kMaxValue - kMinValue)
    {
        return distanceFromFirstDigit + kMinValue;
    }
    return std::nullopt;
}

std::optional<int> MapKeyToDigit(sf::Keyboard::Key key)
{
    if (const std::optional<int> digit = MapKeyToDigit(key, sf::Keyboard::Key::Num1))
    {
        return digit;
    }
    return MapKeyToDigit(key, sf::Keyboard::Key::Numpad1);
}
}

GameScreen::GameScreen(IMenu& menu, const sf::Font& font)
    : m_menu(menu), m_font(font), m_boardView(font, GetBoardTopLeft()), m_numberPad(font, GetNumberPadTopLeft()),
      m_title(font, kTitleText, kSmallTitleFontSize, kSmallTitleSpacing),
      m_mistakesText(font, std::string(), kMistakesFontSize),
      m_backButton(font, std::string(kBackButtonLabel), kBackButtonCenter, {kBackButtonWidth, kCornerButtonHeight}),
      m_endPanel(font)
{
    m_title.CenterAbove(GetNumberPadTopLeft(), kPadWidth, kTitlePadSpacing);
    InitializeMistakesText();
}

void GameScreen::Start(IGame& game)
{
    game.AddListener(this);
    m_difficultyTitle.emplace(m_font, GetDifficultyName(game.GetDifficulty()), kDifficultyTitleFontSize,
                              kDifficultyTitleSpacing);
    m_difficultyTitle->CenterAbove(GetBoardTopLeft(), kBoardPixelSize, kDifficultyTitleBoardSpacing);
    UpdateMistakesText(game.GetMistakeCount());
}

void GameScreen::OnMistakeCountChanged(std::size_t mistakeCount)
{
    UpdateMistakesText(mistakeCount);
}

void GameScreen::OnGameOver(EGameState state)
{
    m_endPanel.ShowResult(state);
}

void GameScreen::Draw(sf::RenderTarget& target, const IGame& game) const
{
    m_boardView.Draw(target, game);
    target.draw(m_mistakesText);
    m_numberPad.Draw(target, game);
    m_title.Draw(target);
    if (m_difficultyTitle.has_value())
    {
        m_difficultyTitle->Draw(target);
    }
    m_backButton.Draw(target);
    if (IsGameOver(game))
    {
        m_endPanel.Draw(target);
    }
}

void GameScreen::HandleMouseMove(sf::Vector2f mousePosition, const IGame& game)
{
    m_backButton.UpdateHover(mousePosition);
    m_endPanel.HandleMouseMove(mousePosition);
    if (!IsGameOver(game))
    {
        m_numberPad.HandleMouseMove(mousePosition, game);
    }
}

void GameScreen::HandleClick(sf::Vector2f mousePosition, IGame& game)
{
    if (m_backButton.Contains(mousePosition))
    {
        ReturnToMenu(game);
    }
    else if (IsGameOver(game))
    {
        HandleEndPanelClick(mousePosition, game);
    }
    else
    {
        HandleGameplayClick(mousePosition, game);
    }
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

void GameScreen::HandleGameplayClick(sf::Vector2f mousePosition, IGame& game)
{
    if (const std::optional<CellPosition> cell = m_boardView.FindCellAt(mousePosition))
    {
        game.SelectCell(cell->row, cell->column);
        return;
    }
    if (const std::optional<int> value = m_numberPad.FindValueAt(mousePosition, game))
    {
        game.EnterValue(*value);
    }
}

void GameScreen::HandleEndPanelClick(sf::Vector2f mousePosition, IGame& game)
{
    if (m_endPanel.IsMenuClicked(mousePosition))
    {
        ReturnToMenu(game);
    }
}

void GameScreen::ReturnToMenu(IGame& game)
{
    game.RemoveListener(this);
    m_menu.ReturnToMainMenu();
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

    return {(kWindowSize.x - totalWidth) / kHalf, (kWindowSize.y - kBoardPixelSize) / kHalf};
}

void GameScreen::InitializeMistakesText()
{
    m_mistakesText.setFillColor(kInkColor);
    const sf::Vector2f padTopLeft = GetNumberPadTopLeft();
    m_mistakesText.setPosition({padTopLeft.x + kPadWidth / kHalf, padTopLeft.y + kPadHeight + kMistakesPadSpacing});
}

void GameScreen::UpdateMistakesText(std::size_t mistakeCount)
{
    m_mistakesText.setString(std::string(kMistakesPrefix) + std::to_string(mistakeCount) +
                             std::string(kMistakesSeparator) + std::to_string(kMaxMistakes));
    const sf::FloatRect bounds = m_mistakesText.getLocalBounds();
    m_mistakesText.setOrigin({bounds.getCenter().x, bounds.position.y});
}
}
