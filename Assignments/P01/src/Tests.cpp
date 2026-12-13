/*
    Gabriel Moreno Yegres
    CMPS 2143 - P01 Blackjack

    Automated tests for hand scoring, game rules,
    betting, dealer behavior, and payouts.
*/

#include "Blackjack.hpp"
#include <iostream>
// Keep automated assertions active in Release builds.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <stdexcept>

using namespace std;

// Reports a failed test condition.
void check(bool condition)
{
    if (!condition)
    {
        throw runtime_error("Test condition failed.");
    }
}

// Tests Ace values and natural Blackjack.
void testHand()
{
    Hand hand;

    hand.addCard(Card(0));
    hand.addCard(Card(5));

    check(hand.value() == 17);
    check(hand.isSoft());

    hand.addCard(Card(9));

    check(hand.value() == 17);
    check(!hand.isSoft());

    hand.clear();
    hand.addCard(Card(0));
    hand.addCard(Card(12));

    check(hand.isBlackjack());

    cout << "Hand scoring: PASSED" << endl;
}

// Tests invalid bets and actions.
void testInvalidActions()
{
    Blackjack game;

    check(game.getChips() == 100);
    check(!game.placeBet(0));
    check(!game.placeBet(-10));
    check(!game.placeBet(101));
    check(!game.hit());
    check(!game.stand());
    check(!game.nextRound());
    check(game.getChips() == 100);

    cout << "Invalid actions: PASSED" << endl;
}

// Tests the 3:2 natural Blackjack payout.
void testBlackjack()
{
    Deck deck({Card(0), Card(5),
               Card(12), Card(8)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.getPhase() == Phase::RoundOver);
    check(game.getChips() == 115);

    // Tests integer division with an odd bet.
    Blackjack oddGame(deck);

    check(oddGame.placeBet(5));
    check(oddGame.getPhase() == Phase::RoundOver);
    check(oddGame.getChips() == 107);

    cout << "Natural Blackjack: PASSED" << endl;
}

// Tests when the player goes over 21.
void testPlayerBust()
{
    Deck deck({Card(9), Card(5),
               Card(8), Card(7), Card(4)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.isDealerCardHidden());
    check(game.hit());
    check(game.getPlayerHand().value() > 21);
    check(game.getChips() == 90);
    check(game.getPhase() == Phase::RoundOver);
    check(!game.isDealerCardHidden());

    cout << "Player bust: PASSED" << endl;
}

// Tests when the dealer goes over 21.
void testDealerBust()
{
    Deck deck({Card(9), Card(9 + 13),
               Card(8), Card(5), Card(12)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.stand());
    check(game.getDealerHand().value() > 21);
    check(game.getChips() == 110);

    cout << "Dealer bust: PASSED" << endl;
}

// Tests a tie and the return of the bet.
void testPush()
{
    Deck deck({Card(9), Card(22),
               Card(7), Card(20)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.stand());
    check(game.getChips() == 100);

    cout << "Push: PASSED" << endl;
}

// Tests that the dealer stands on soft 17.
void testSoft17()
{
    Deck deck({Card(9), Card(0),
               Card(7), Card(5), Card(12)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.stand());
    check(game.getDealerHand().value() == 17);
    check(game.getDealerHand().size() == 2);
    check(game.getChips() == 110);

    cout << "Dealer soft 17: PASSED" << endl;
}

// Tests preparation for another round.
void testNextRound()
{
    Deck deck({Card(0), Card(5),
               Card(12), Card(8)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.nextRound());
    check(game.getPhase() == Phase::Betting);
    check(game.getPlayerHand().size() == 0);
    check(game.getDealerHand().size() == 0);
    check(game.getBet() == 0);
    check(game.getChips() == 115);

    cout << "Next round: PASSED" << endl;
}

// Tests scoring when a hand contains multiple Aces.
void testMultipleAces()
{
    Hand hand;

    hand.addCard(Card(0));
    hand.addCard(Card(13));
    hand.addCard(Card(8));

    check(hand.value() == 21);
    check(hand.isSoft());
    check(!hand.isBlackjack());

    cout << "Multiple Aces: PASSED" << endl;
}

// Tests when both the player and dealer have Blackjack.
void testBothBlackjack()
{
    Deck deck({Card(0), Card(13),
               Card(12), Card(25)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.getPhase() == Phase::RoundOver);
    check(game.getPlayerHand().isBlackjack());
    check(game.getDealerHand().isBlackjack());
    check(game.getChips() == 100);

    cout << "Both Blackjack: PASSED" << endl;
}

// Tests that the dealer must hit on 16.
void testDealerHit16()
{
    Deck deck({Card(9), Card(22),
               Card(8), Card(5), Card(1)});

    Blackjack game(deck);

    check(game.placeBet(10));
    check(game.stand());
    check(game.getDealerHand().size() == 3);
    check(game.getDealerHand().value() == 18);
    check(game.getChips() == 110);

    cout << "Dealer hits on 16: PASSED" << endl;
}

// Tests that King, Queen, and 5 result in a bust.
void testFaceCardBust()
{
    Hand hand;

    hand.addCard(Card(12));
    hand.addCard(Card(11));
    hand.addCard(Card(4));

    check(hand.value() == 25);
    check(hand.value() > 21);
    check(!hand.isBlackjack());

    cout << "Face card bust: PASSED" << endl;
}

// Runs all automated tests and reports the result.
int runTests()
{
    cout << "\nBLACKJACK AUTOMATED TESTS\n";
    cout << "--------------------------\n";

    try
    {
        testHand();
        testInvalidActions();
        testBlackjack();
        testPlayerBust();
        testDealerBust();
        testPush();
        testSoft17();
        testNextRound();
        testMultipleAces();
        testBothBlackjack();
        testDealerHit16();
        testFaceCardBust();

        cout << "\nAll tests passed!" << endl;
        return 0;
    }
    catch (const exception& e)
    {
        cerr << "\nFAILED: " << e.what() << endl;
        return 1;
    }
}
