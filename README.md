# Sudoku

A Sudoku game written in C++20 with SFML 3.

## How to play

1. Pick a level (Easy, Medium, Hard or Expert) and press **Play**.
2. Click a cell, then press a digit on the number pad or on the keyboard.
3. **Blue** digits are given, **black** digits are correct and **red** digits are wrong. A wrong digit can be replaced.
4. A digit disappears from the number pad once it is placed correctly in all nine cells.
5. Three mistakes end the game with **Game over**. A complete board ends it with **You win!**
6. **Back to Menu** returns to the main menu. **Exit** or **Esc** closes the game.

## Design

- **SudokuLogic** holds all the game rules and exposes only interfaces and enums: `IMenu`, `IGame`, `IGameListener`, `EDifficulty`, `EScreen`, `ECellState`, `EGameState`.
- **SudokuGUI** draws the game and forwards clicks and keys to the logic. It keeps no game state and reads everything from `IMenu` and `IGame`.
- **SudokuTests** tests the logic with GoogleTest and GoogleMock.
- **Factory:** `IMenu::Produce` and `IGame::Produce` create the objects behind the interfaces.
- **Observer:** `Game` (subject) notifies every `IGameListener` when the game is won or lost. `GameScreen` (observer) then shows the end panel.
- **Puzzles:** a backtracking solver fills an empty board, then digits are removed while the puzzle keeps exactly one solution. Given digits: Easy 40, Medium 34, Hard 30, Expert 26.

## Run

Open `Sudoku.sln` in Visual Studio 2022, set `SudokuGUI` as the startup project and press **F5**.
