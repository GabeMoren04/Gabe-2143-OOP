/*
    Gabriel Moreno Yegres
    CMPS 2143 - P01 Blackjack

    Implements the Hand class and calculates
    Blackjack hand values.
*/

#include "Hand.hpp"

// Adds a card to the hand.
void Hand::addCard(const Card& c)
{
    cards.push_back(c);
}

// Removes all cards from the hand.
void Hand::clear()
{
    cards.clear();
}

// Returns the number of cards.
int Hand::size() const
{
    return static_cast<int>(cards.size());
}

// Returns a card at the specified index.
const Card& Hand::at(int i) const
{
    return cards.at(i);
}

// Calculates the best possible Blackjack value.
int Hand::value() const
{
    int total = 0;
    int aces = 0;

    for (const Card& card : cards)
    {
        int rank = card.getRank();

        if (rank == 0)
        {
            total += 11;
            aces++;
        }
        else if (rank >= 9)
        {
            total += 10;
        }
        else
        {
            total += rank + 1;
        }
    }

    // Change an Ace from 11 to 1 to avoid busting.
    while (total > 21 && aces > 0)
    {
        total -= 10;
        aces--;
    }

    return total;
}

// Checks whether an Ace is counted as 11.
bool Hand::isSoft() const
{
    int total = 0;
    bool hasAce = false;

    for (const Card& card : cards)
    {
        int rank = card.getRank();

        if (rank == 0)
        {
            total++;
            hasAce = true;
        }
        else if (rank >= 9)
        {
            total += 10;
        }
        else
        {
            total += rank + 1;
        }
    }

    return hasAce && total + 10 <= 21;
}

// A natural Blackjack requires exactly two cards.
bool Hand::isBlackjack() const
{
    return size() == 2 && value() == 21;
}
