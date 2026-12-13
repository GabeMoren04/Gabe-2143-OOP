#pragma once

#include "Card.hpp"
#include <vector>

// Stores the cards in a player's or dealer's hand.
class Hand
{
private:
    std::vector<Card> cards;

public:
    void addCard(const Card& c);
    void clear();
    int size() const;
    const Card& at(int i) const;

    // Blackjack scoring functions.
    int value() const;
    bool isSoft() const;
    bool isBlackjack() const;
};
