# Single-Deck Blackjack

## Author

Joshua Medikondu

## Project Description

This project is a C++ implementation of a single-deck Blackjack casino game. The program deals cards to a player and dealer, calculates hand totals, allows the player to hit or stand, and determines the final winner.

The program also estimates the player's probability of winning by simulating 20,000 possible dealer outcomes using the remaining cards in the deck.

## Programming Approaches

The program uses a `Card` structure to represent each card's rank, suit, and value. A vector stores the 52 cards in a standard deck. The deck is shuffled using the C++ random library.

The program calculates hand values by treating an ace as 11 when possible and changing it to 1 if the hand would otherwise bust. The dealer follows the standard rule of drawing cards while the total is below 17.

Probability is calculated through repeated simulations. Each simulation creates a copy of the remaining deck, randomly deals the dealer's hidden card, completes the dealer's hand, and records whether the player wins. The winning probability is calculated from the number of simulated wins divided by 20,000 simulations.

## How to Compile and Run

Open the project in a C++ IDE and open src/Blackjack.cpp. Compile and run the program. The game will appear in the program’s terminal or console. Follow the prompts to choose whether to hit or stand.

## Limitations

The program does not include betting, splitting pairs, doubling down, insurance, or multiple players. The probability is an estimate based on 20,000 simulations, so it may vary slightly each time the program runs.

## Date Published

December 16, 2026
