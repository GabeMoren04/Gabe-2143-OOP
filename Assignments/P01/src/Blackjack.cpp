/*
    Gabriel Moreno Yegres
    CMPS 2143 - P01 Blackjack

    Implements the Blackjack game rules, betting,
    player actions, dealer actions, and payouts.
*/

#include "Blackjack.hpp"

// Creates a normal Blackjack game.
Blackjack::Blackjack() = default;

// Creates a game with a predetermined deck for testing.
Blackjack::Blackjack(const Deck& testDeck)
    : deck(testDeck), stackedDeck(true)
{
}

// Places a valid bet and starts the round.
bool Blackjack::placeBet(int amount)
{
    if (phase != Phase::Betting ||
        amount <= 0 || amount > chips)
    {
        return false;
    }

    bet = amount;
    chips -= bet;

    player.clear();
    dealer.clear();

    // Use a fresh shuffled deck during normal gameplay.
    if (!stackedDeck)
    {
        deck.reset();
        deck.shuffle();
    }

    phase = Phase::PlayerTurn;
    message = "Choose Hit or Stand.";

    dealInitialCards();

    return true;
}

// Deals two cards to the player and dealer.
void Blackjack::dealInitialCards()
{
    player.addCard(deck.deal());
    dealer.addCard(deck.deal());
    player.addCard(deck.deal());
    dealer.addCard(deck.deal());

    // Check for natural Blackjack.
    if (player.isBlackjack() && dealer.isBlackjack())
    {
        finishRound(bet, "Push! Both have Blackjack.");
    }
    else if (player.isBlackjack())
    {
        finishRound(bet * 5 / 2, "Blackjack! You win!");
    }
    else if (dealer.isBlackjack())
    {
        finishRound(0, "Dealer has Blackjack. You lose.");
    }
}

// Gives the player another card.
bool Blackjack::hit()
{
    if (phase != Phase::PlayerTurn)
    {
        return false;
    }

    player.addCard(deck.deal());

    if (player.value() > 21)
    {
        finishRound(0, "Bust! You lose.");
    }
    else if (player.value() == 21)
    {
        dealerTurn();
    }
    else
    {
        message = "Choose Hit or Stand.";
    }

    return true;
}

// Ends the player's turn.
bool Blackjack::stand()
{
    if (phase != Phase::PlayerTurn)
    {
        return false;
    }

    dealerTurn();

    return true;
}

// Dealer draws until reaching at least 17.
void Blackjack::dealerTurn()
{
    while (dealer.value() < 17)
    {
        dealer.addCard(deck.deal());
    }

    resolveRound();
}

// Compares the final player and dealer scores.
void Blackjack::resolveRound()
{
    int playerScore = player.value();
    int dealerScore = dealer.value();

    if (playerScore > 21)
    {
        finishRound(0, "Bust! You lose.");
    }
    else if (dealerScore > 21)
    {
        finishRound(bet * 2, "Dealer busts! You win!");
    }
    else if (playerScore > dealerScore)
    {
        finishRound(bet * 2, "You win!");
    }
    else if (playerScore < dealerScore)
    {
        finishRound(0, "Dealer wins.");
    }
    else
    {
        finishRound(bet, "Push! Your bet is returned.");
    }
}

// Applies the payout and ends the current round.
void Blackjack::finishRound(
    int payout, const std::string& result)
{
    chips += payout;
    message = result;
    phase = Phase::RoundOver;
}

// Prepares the game for another round.
bool Blackjack::nextRound()
{
    if (phase != Phase::RoundOver || chips < 1)
    {
        return false;
    }

    player.clear();
    dealer.clear();

    bet = 0;
    phase = Phase::Betting;
    message = "Place your bet.";

    return true;
}

// Returns the player's current chip balance.
int Blackjack::getChips() const
{
    return chips;
}

// Returns the current bet.
int Blackjack::getBet() const
{
    return bet;
}

// Returns the current game phase.
Phase Blackjack::getPhase() const
{
    return phase;
}

// Returns the player's hand.
const Hand& Blackjack::getPlayerHand() const
{
    return player;
}

// Returns the dealer's hand.
const Hand& Blackjack::getDealerHand() const
{
    return dealer;
}

// Returns the current game message.
const std::string& Blackjack::getMessage() const
{
    return message;
}

// Hides the dealer's second card during the player's turn.
bool Blackjack::isDealerCardHidden() const
{
    return phase == Phase::PlayerTurn;
}
