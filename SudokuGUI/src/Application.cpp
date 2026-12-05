#include "Application.h"

#include "Theme.h"

#include <SFML/Window/Event.hpp>

#include <optional>
#include <stdexcept>
#include <string>

namespace sudoku::gui
{
namespace
{
sf::Font LoadFont()
{
    sf::Font font;
    if (!font.openFromFile(std::string(kFontPath)))
    {
        throw std::runtime_error("Could not load the font from " + std::string(kFontPath));
    }
    return font;
}

sf::FloatRect CalculateViewport(sf::Vector2u windowSize, sf::Vector2f logicalSize)
{
    const float windowRatio = static_cast<float>(windowSize.x) / static_cast<float>(windowSize.y);
    const float logicalRatio = logicalSize.x / logicalSize.y;

    float width = kFullViewport;
    float height = kFullViewport;
    float left = 0.f;
    float top = 0.f;

    if (windowRatio > logicalRatio)
    {
        width = logicalRatio / windowRatio;
        left = (kFullViewport - width) / kHalf;
    }
    else
    {
        height = windowRatio / logicalRatio;
        top = (kFullViewport - height) / kHalf;
    }

    return sf::FloatRect({left, top}, {width, height});
}
}

Application::Application()
    : m_window(sf::VideoMode::getDesktopMode(), std::string(kWindowTitle), sf::State::Fullscreen), m_font(LoadFont()),
      m_background(kWindowSize, m_font), m_menu(IMenu::Produce()), m_menuScreen(*m_menu, m_font),
      m_gameScreen(*m_menu, m_font),
      m_exitButton(m_font, std::string(kExitButtonLabel), kExitButtonCenter, {kExitButtonWidth, kCornerButtonHeight})
{
    m_window.setFramerateLimit(kFrameRateLimit);
    sf::View view(kWindowCenter, kWindowSize);
    view.setViewport(CalculateViewport(m_window.getSize(), kWindowSize));
    m_window.setView(view);
}

void Application::Run()
{
    while (m_window.isOpen())
    {
        ProcessEvents();
        Render();
    }
}

void Application::ProcessEvents()
{
    while (const std::optional<sf::Event> event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
        else
        {
            HandleEvent(*event);
        }
    }
}

void Application::HandleEvent(const sf::Event& event)
{
    if (const auto* mouseMove = event.getIf<sf::Event::MouseMoved>())
    {
        HandleMouseMove(m_window.mapPixelToCoords(mouseMove->position));
    }
    else if (const auto* mouseButton = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mouseButton->button == sf::Mouse::Button::Left)
        {
            HandleClick(m_window.mapPixelToCoords(mouseButton->position));
        }
    }
    else if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        HandleKeyPress(keyPressed->code);
    }
}

void Application::HandleMouseMove(sf::Vector2f mousePosition)
{
    m_exitButton.UpdateHover(mousePosition);
    if (IsMainMenuShown())
    {
        m_menuScreen.HandleMouseMove(mousePosition);
    }
    else if (IsGameShown())
    {
        m_gameScreen.HandleMouseMove(mousePosition, GetGame());
    }
}

void Application::HandleClick(sf::Vector2f mousePosition)
{
    if (m_exitButton.Contains(mousePosition))
    {
        m_window.close();
    }
    else if (IsMainMenuShown())
    {
        m_menuScreen.HandleClick(mousePosition);
        if (IsGameShown())
        {
            m_gameScreen.Start(GetGame());
        }
    }
    else if (IsGameShown())
    {
        m_gameScreen.HandleClick(mousePosition, GetGame());
    }
    HandleMouseMove(mousePosition);
}

void Application::HandleKeyPress(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        m_window.close();
    }
    else if (IsGameShown())
    {
        m_gameScreen.HandleKeyPress(key, GetGame());
    }
}

void Application::Render()
{
    m_window.clear();
    m_background.Draw(m_window);
    if (IsMainMenuShown())
    {
        m_menuScreen.Draw(m_window);
    }
    else if (IsGameShown())
    {
        m_gameScreen.Draw(m_window, GetGame());
    }
    m_exitButton.Draw(m_window);
    m_window.display();
}

bool Application::IsMainMenuShown() const
{
    return m_menu->GetCurrentScreen() == EScreen::MainMenu;
}

bool Application::IsGameShown() const
{
    return m_menu->GetCurrentScreen() == EScreen::Game;
}

IGame& Application::GetGame() const
{
    return *m_menu->GetGame();
}
}
