#pragma once

#include "GameView.hpp"
#include "Blackjack.hpp"

// Provides the FTXUI interface for Blackjack.
class TuiView : public GameView
{
private:
    Blackjack& game;

public:
    explicit TuiView(Blackjack& g) : game(g) {}

    // Runs the interactive terminal interface.
    void run() override;
};
