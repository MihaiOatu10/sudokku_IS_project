#pragma once

#include "BoardView.h"
#include "Button.h"
#include "EndPanel.h"
#include "NumberPad.h"
#include "TitleText.h"

#include "SudokuLogic/EGameState.h"
#include "SudokuLogic/IGame.h"
#include "SudokuLogic/IGameListener.h"
#include "SudokuLogic/IMenu.h"

#include <SFML/Graphics.hpp>

#include <optional>

namespace sudoku::gui
{
class GameScreen : public IGameListener
{
  public:
    GameScreen(IMenu& menu, const sf::Font& font);

    void Start(IGame& game);
    void OnMistakeCountChanged(std::size_t mistakeCount) override;
    void OnGameOver(EGameState state) override;

    void Draw(sf::RenderTarget& target, const IGame& game) const;
    void HandleMouseMove(sf::Vector2f mousePosition, const IGame& game);
    void HandleClick(sf::Vector2f mousePosition, IGame& game);
    void HandleKeyPress(sf::Keyboard::Key key, IGame& game);

  private:
    sf::Vector2f GetBoardTopLeft() const;
    sf::Vector2f GetNumberPadTopLeft() const;
    void InitializeMistakesText();
    void UpdateMistakesText(std::size_t mistakeCount);
    void HandleGameplayClick(sf::Vector2f mousePosition, IGame& game);
    void HandleEndPanelClick(sf::Vector2f mousePosition, IGame& game);
    void ReturnToMenu(IGame& game);

    IMenu& m_menu;
    const sf::Font& m_font;
    BoardView m_boardView;
    NumberPad m_numberPad;
    TitleText m_title;
    std::optional<TitleText> m_difficultyTitle;
    sf::Text m_mistakesText;
    Button m_backButton;
    EndPanel m_endPanel;
};
}
