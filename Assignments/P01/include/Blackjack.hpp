#pragma once

#include "Deck.hpp"
#include "Hand.hpp"
#include <string>

// Represents the current phase of the game.
enum class Phase
{
    Betting,
    PlayerTurn,
    RoundOver
};

// Controls the rules and state of Blackjack.
class Blackjack
{
private:
    Deck deck;
    Hand player;
    Hand dealer;

    int chips = 100;    
    int bet = 0;

    Phase phase = Phase::Betting;
    std::string message = "Place your bet.";

    bool stackedDeck = false;

    // Internal game functions.
    void dealInitialCards();
    void dealerTurn();
    void resolveRound();
    void finishRound(int payout,
                     const std::string& result);

public:
    Blackjack();

    // Constructor for automated testing.
    explicit Blackjack(const Deck& testDeck);

    // Player actions.
    bool placeBet(int amount);
    bool hit();
    bool stand();
    bool nextRound();

    // Read-only access to the game state.
    int getChips() const;
    int getBet() const;
    Phase getPhase() const;
    const Hand& getPlayerHand() const;
    const Hand& getDealerHand() const;
    const std::string& getMessage() const;
    bool isDealerCardHidden() const;
};
