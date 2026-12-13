# P01 - Blackjack

## Author
Gabriel Moreno Yegres

## Course
CMPS 2143 - Object-Oriented Programming

## Description
This program is a Blackjack card game written in C++.
The player starts with 100 chips and places a bet before
each round. The player can hit or stand while competing
against the dealer.

The program includes two different interfaces, a text-based
console interface and an interactive terminal interface
using FTXUI.

## Features
- Standard 52-card deck
- Random card shuffling
- Betting and chip management
- Hit and stand actions
- Ace values of 1 or 11
- Natural Blackjack with a 3:2 payout
- Dealer stands on soft 17
- Hidden dealer card during the player's turn
- Win, loss, bust, and push outcomes
- Multiple rounds
- Automated testing

## Object-Oriented Programming
The program uses encapsulation, inheritance, polymorphism,
and composition. The game logic is separated from the
user interfaces so both interfaces use the same game rules.

## Requirements
- C++17
- CMake 3.20 or newer
- FTXUI (downloaded automatically by CMake)

## Build Instructions

```bash
cmake -S . -B build
cmake --build build
```

## Running the Program

Interactive terminal interface:

```bash
./build/game
```

Text-based console interface:

```bash
./build/game --text
```

Automated tests:

```bash
./build/game --test
```

## Testing
The program includes 12 automated tests covering:

- Hand scoring
- Invalid actions
- Natural Blackjack (even and odd bet payouts)
- Player bust
- Dealer bust
- Push
- Dealer soft 17
- Next round
- Multiple Aces
- Both Blackjack
- Dealer hits on 16
- Face card bust

All 12 automated tests passed successfully on macOS.

## Gameplay Screenshot

![Blackjack Gameplay](blackjack.png)

## Known Issues

No known issues were found during automated testing
or manual gameplay on macOS.

## Starter Code

The Card and Deck classes were provided as starter
code by the instructor.

- Card: Represents a playing card using an integer
  from 0 to 51 and provides its rank, suit, and
  display symbols.
- Deck: Manages the 52-card deck, including
  shuffling, dealing, resetting, and stacked decks
  for automated testing.