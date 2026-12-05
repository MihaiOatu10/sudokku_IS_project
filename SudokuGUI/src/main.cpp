#include "Application.h"

#include <exception>

int main()
{
    try
    {
        sudoku::gui::Application application;
        application.Run();
    }
    catch (const std::exception&)
    {
        return 1;
    }
    return 0;
}
