/*
    Gabriel Moreno Yegres
    CMPS 2143 - P01 Blackjack

    Implements the text-based Blackjack interface.
    Displays cards, scores, bets, and player options.
*/

#include "ConsoleView.hpp"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Displays the current game information.
void ConsoleView::displayGame() const
{
    cout << "\n================================\n";
    cout << "           BLACKJACK\n";
    cout << "================================\n";

    cout << "Chips: " << game.getChips() << endl;
    cout << "Current bet: " << game.getBet() << endl;

    const Hand& dealer = game.getDealerHand();
    const Hand& player = game.getPlayerHand();

    // Display the dealer's cards.
    cout << "\nDealer: ";

    for (int i = 0; i < dealer.size(); i++)
    {
        if (i == 1 && game.isDealerCardHidden())
        {
            cout << "[??] ";
        }
        else
        {
            cout << "[" << dealer.at(i).toString()
                 << "] ";
        }
    }

    if (!game.isDealerCardHidden())
    {
        cout << " Score: " << dealer.value();
    }

    // Display the player's cards and score.
    cout << "\nPlayer: ";

    for (int i = 0; i < player.size(); i++)
    {
        cout << "[" << player.at(i).toString()
             << "] ";
    }

    cout << " Score: " << player.value() << endl;

    cout << "\n" << game.getMessage() << endl;
    cout << "================================\n";
}

// Runs the console interface until the player quits.
void ConsoleView::run()
{
    string input;

    while (true)
    {
        displayGame();

        // Allow the player to place a bet.
        if (game.getPhase() == Phase::Betting)
        {
            cout << "Enter your bet or Q to quit: ";

            if (!getline(cin, input))
            {
                break;
            }

            if (input == "q" || input == "Q")
            {
                break;
            }

            int amount;
            char extra;
            istringstream stream(input);

            if (!(stream >> amount) ||
                (stream >> extra) ||
                !game.placeBet(amount))
            {
                cout << "Invalid bet. Try again.\n";
            }
        }

        // Allow the player to hit or stand.
        else if (game.getPhase() == Phase::PlayerTurn)
        {
            cout << "[H] Hit  [S] Stand  [Q] Quit: ";

            if (!getline(cin, input))
            {
                break;
            }

            if (input == "h" || input == "H")
            {
                game.hit();
            }
            else if (input == "s" || input == "S")
            {
                game.stand();
            }
            else if (input == "q" || input == "Q")
            {
                break;
            }
            else
            {
                cout << "Invalid choice. Try again.\n";
            }
        }

        // Allow another round after the result.
        else if (game.getPhase() == Phase::RoundOver)
        {
            if (game.getChips() < 1)
            {
                cout << "Not enough chips. Game over!\n";
                break;
            }

            cout << "[N] Next round  [Q] Quit: ";

            if (!getline(cin, input))
            {
                break;
            }

            if (input == "n" || input == "N")
            {
                game.nextRound();
            }
            else if (input == "q" || input == "Q")
            {
                break;
            }
            else
            {
                cout << "Invalid choice. Try again.\n";
            }
        }
    }

    cout << "\nFinal chips: " << game.getChips() << endl;
    cout << "Thanks for playing Blackjack!\n";
}
