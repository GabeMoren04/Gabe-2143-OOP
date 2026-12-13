#pragma once

#include "GameView.hpp"
#include "Blackjack.hpp"

// Provides a text-based interface for Blackjack.
class ConsoleView : public GameView
{
private:
    Blackjack& game;

    // Displays the current game state.
    void displayGame() const;

public:
    explicit ConsoleView(Blackjack& g) : game(g) {}

    // Runs the console version of Blackjack.
    void run() override;
};