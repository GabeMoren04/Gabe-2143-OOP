/*
    Gabriel Moreno Yegres
    CMPS 2143 - P01 Blackjack

    Selects the game interface and runs Blackjack
    using polymorphism or runs the automated tests.
*/

#include "Blackjack.hpp"
#include "GameView.hpp"
#include "ConsoleView.hpp"
#include "TuiView.hpp"

#include <iostream>
#include <memory>
#include <string>

using namespace std;

// Function prototype for automated tests.
int runTests();

int main(int argc, char* argv[])
{
    // Run automated tests when requested.
    if (argc > 1 && string(argv[1]) == "--test")
    {
    return runTests();
    }

    Blackjack game;
    unique_ptr<GameView> view;

    // Select the requested game interface.
    if (argc > 1 && string(argv[1]) == "--text")
    {
        view = make_unique<ConsoleView>(game);
    }
    else
    {
        view = make_unique<TuiView>(game);
    }

    // Run the selected interface using polymorphism.
    view->run();

    return 0;
}
