#pragma once

#include "SudokuLogic/EDifficulty.h"
#include "SudokuLogic/EScreen.h"
#include "SudokuLogic/IGame.h"

#include <memory>
#include <optional>

namespace sudoku
{

class IMenu
{
public:
    static std::unique_ptr<IMenu> Produce();

    virtual ~IMenu() = default;

    virtual void SelectDifficulty(EDifficulty difficulty) = 0;
    virtual std::optional<EDifficulty> GetSelectedDifficulty() const = 0;
    virtual bool IsPlayUnlocked() const = 0;

    virtual void Play() = 0;
    virtual void ReturnToMainMenu() = 0;
    virtual EScreen GetCurrentScreen() const = 0;

    virtual IGame* GetGame() const = 0;
};

}
