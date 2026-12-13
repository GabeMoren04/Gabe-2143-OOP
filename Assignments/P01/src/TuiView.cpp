/*
    Gabriel Moreno Yegres
    CMPS 2143 - P01 Blackjack

    Implements the interactive FTXUI interface.
    Displays cards, chip balances, and game controls.
*/

#include "TuiView.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"

#include <string>
#include <sstream>

using namespace std;
using namespace ftxui;

// Creates a visual representation of a playing card.
static Element drawCard(const Card& card, bool hidden)
{
    if (hidden)
    {
        return vbox({
            text("???") | center,
            text("###") | center,
            text("???") | center
        }) | border | size(WIDTH, EQUAL, 9);
    }

    return vbox({
        text(card.rankSymbol()),
        text(card.suitSymbol()) | center,
        text(card.rankSymbol()) | align_right
    }) | border
       | size(WIDTH, EQUAL, 9)
       | color(card.isRed() ? Color::Red : Color::White);
}

// Displays all cards in a hand.
static Element drawHand(const Hand& hand, bool hideSecond)
{
    Elements cards;

    for (int i = 0; i < hand.size(); i++)
    {
        cards.push_back(
            drawCard(hand.at(i), hideSecond && i == 1)
        );
    }

    if (cards.empty())
    {
        return text("No cards dealt");
    }

    return hbox(cards);
}

// Runs the interactive Blackjack interface.
void TuiView::run()
{
    auto screen = ScreenInteractive::TerminalOutput();

    string betInput = "10";
    string errorMessage;

    // Betting controls.
    auto input = Input(&betInput, "Enter bet");

    auto betButton = Button("Place Bet", [&]
    {
        int amount;
        char extra;
        istringstream stream(betInput);

        if (!(stream >> amount) ||
            (stream >> extra) ||
            !game.placeBet(amount))
        {
            errorMessage = "Invalid bet. Try again.";
        }
        else
        {
            errorMessage.clear();
        }
    });

    // Player action buttons.
    auto hitButton = Button("Hit", [&]
    {
        game.hit();
    });

    auto standButton = Button("Stand", [&]
    {
        game.stand();
    });

    auto nextButton = Button("Next Round", [&]
    {
        game.nextRound();
        errorMessage.clear();
    });

    auto quitButton = Button("Quit", [&]
    {
        screen.ExitLoopClosure()();
    });

    // Only show controls for the current game phase.
    auto betting = Container::Horizontal({
        input,
        betButton
    }) | Maybe([&]
    {
        return game.getPhase() == Phase::Betting;
    });

    auto playing = Container::Horizontal({
        hitButton,
        standButton
    }) | Maybe([&]
    {
        return game.getPhase() == Phase::PlayerTurn;
    });

    auto nextRound = nextButton | Maybe([&]
    {
        return game.getPhase() == Phase::RoundOver &&
               game.getChips() >= 1;
    });

    auto controls = Container::Vertical({
        betting,
        playing,
        nextRound,
        quitButton
    });

    // Draws the current game state.
    auto renderer = Renderer(controls, [&]
    {
        const Hand& dealer = game.getDealerHand();
        const Hand& player = game.getPlayerHand();

        bool hidden = game.isDealerCardHidden();

        ostringstream chips;
        chips << game.getChips();

        string dealerScore = hidden
            ? "?"
            : to_string(dealer.value());

        Elements display;

        display.push_back(
            text("BLACKJACK") | bold | center |
            color(Color::GreenLight)
        );

        display.push_back(separator());

        display.push_back(
            hbox({
                text("Chips: " + chips.str()),
                filler(),
                text("Bet: " + to_string(game.getBet()))
            })
        );

        display.push_back(separator());

        display.push_back(
            text("Dealer - Score: " + dealerScore) | bold
        );

        display.push_back(drawHand(dealer, hidden));
        display.push_back(separator());

        display.push_back(
            text("Player - Score: " +
                 to_string(player.value())) | bold
        );

        display.push_back(drawHand(player, false));
        display.push_back(separator());

        display.push_back(
            text(game.getMessage()) | bold | center
        );

        if (!errorMessage.empty())
        {
            display.push_back(
                text(errorMessage) | color(Color::Red)
            );
        }

        if (game.getChips() < 1 &&
            game.getPhase() == Phase::RoundOver)
        {
            display.push_back(
                text("Not enough chips. Game over!") |
                color(Color::Red) | center
            );
        }

        display.push_back(separator());

        if (game.getPhase() == Phase::Betting)
        {
            display.push_back(hbox({
                input->Render() | border |
                    size(WIDTH, EQUAL, 15),
                betButton->Render()
            }) | center);
        }
        else if (game.getPhase() == Phase::PlayerTurn)
        {
            display.push_back(hbox({
                hitButton->Render(),
                standButton->Render()
            }) | center);
        }
        else if (game.getChips() >= 1)
        {
            display.push_back(
                nextButton->Render() | center
            );
        }

        display.push_back(quitButton->Render() | center);

        return vbox(display) | border |
               size(WIDTH, GREATER_THAN, 60);
    });

    screen.Loop(renderer);
}
