#include <algorithm>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

struct Card {
    string rank;
    string suit;
    int value;
};

vector<Card> createDeck() {
    vector<Card> deck;

    vector<string> suits = {
        "Hearts", "Diamonds", "Clubs", "Spades"
    };

    vector<string> ranks = {
        "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };

    for (const string& suit : suits) {
        for (const string& rank : ranks) {
            int value;

            if (rank == "A") {
                value = 11;
            } else if (rank == "J" || rank == "Q" || rank == "K") {
                value = 10;
            } else {
                value = stoi(rank);
            }

            deck.push_back({rank, suit, value});
        }
    }

    return deck;
}

int handValue(const vector<Card>& hand) {
    int total = 0;
    int aces = 0;

    for (const Card& card : hand) {
        total += card.value;

        if (card.rank == "A") {
            aces++;
        }
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }

    return total;
}

bool isBlackjack(const vector<Card>& hand) {
    return hand.size() == 2 && handValue(hand) == 21;
}

void displayHand(const vector<Card>& hand) {
    for (const Card& card : hand) {
        cout << card.rank << " of " << card.suit << endl;
    }

    cout << "Total: " << handValue(hand) << endl;
}

Card drawCard(vector<Card>& deck) {
    Card card = deck.back();
    deck.pop_back();
    return card;
}

void displayProbability(double probability) {
    cout << fixed << setprecision(2);
    cout << "Estimated probability of winning if you stand: "
         << probability * 100 << "%\n";
}

/*
    This function calculates the player's estimated probability of winning
    by simulating many possible dealer hands using the remaining deck.
*/
double calculateWinProbability(
    const vector<Card>& playerHand,
    const Card& dealerUpCard,
    const vector<Card>& remainingDeck,
    mt19937& randomGenerator
) {
    if (handValue(playerHand) > 21) {
        return 0.0;
    }

    const int simulations = 20000;
    int wins = 0;

    for (int i = 0; i < simulations; i++) {
        vector<Card> simulatedDeck = remainingDeck;

        shuffle(
            simulatedDeck.begin(),
            simulatedDeck.end(),
            randomGenerator
        );

        if (simulatedDeck.empty()) {
            continue;
        }

        vector<Card> simulatedDealerHand;
        simulatedDealerHand.push_back(dealerUpCard);
        simulatedDealerHand.push_back(drawCard(simulatedDeck));

        int playerTotal = handValue(playerHand);
        int dealerTotal = handValue(simulatedDealerHand);

        bool playerHasBlackjack = isBlackjack(playerHand);
        bool dealerHasBlackjack = isBlackjack(simulatedDealerHand);

        if (playerHasBlackjack) {
            if (!dealerHasBlackjack) {
                wins++;
            }

            continue;
        }

        if (dealerHasBlackjack) {
            continue;
        }

        while (dealerTotal < 17 && !simulatedDeck.empty()) {
            simulatedDealerHand.push_back(drawCard(simulatedDeck));
            dealerTotal = handValue(simulatedDealerHand);
        }

        if (dealerTotal > 21 ||
            (playerTotal > dealerTotal && playerTotal <= 21)) {
            wins++;
        }
    }

    return static_cast<double>(wins) / simulations;
}

string determineResult(
    const vector<Card>& playerHand,
    const vector<Card>& dealerHand
) {
    int playerTotal = handValue(playerHand);
    int dealerTotal = handValue(dealerHand);

    if (playerTotal > 21) {
        return "You busted. Dealer wins.";
    }

    if (dealerTotal > 21) {
        return "Dealer busted. You win!";
    }

    if (isBlackjack(playerHand) && isBlackjack(dealerHand)) {
        return "Both sides have blackjack. Push.";
    }

    if (isBlackjack(playerHand)) {
        return "Blackjack! You win!";
    }

    if (isBlackjack(dealerHand)) {
        return "Dealer has blackjack. Dealer wins.";
    }

    if (playerTotal > dealerTotal) {
        return "You win!";
    }

    if (playerTotal < dealerTotal) {
        return "Dealer wins.";
    }

    return "Push. Nobody wins.";
}

int main() {
    random_device randomSeed;
    mt19937 randomGenerator(randomSeed());

    cout << "=====================================\n";
    cout << "        SINGLE-DECK BLACKJACK\n";
    cout << "=====================================\n\n";

    vector<Card> deck = createDeck();

    shuffle(deck.begin(), deck.end(), randomGenerator);

    vector<Card> playerHand;
    vector<Card> dealerHand;

    playerHand.push_back(drawCard(deck));
    dealerHand.push_back(drawCard(deck));
    playerHand.push_back(drawCard(deck));
    dealerHand.push_back(drawCard(deck));

    Card dealerUpCard = dealerHand[1];

    cout << "Dealer's visible card:\n";
    cout << dealerUpCard.rank << " of "
         << dealerUpCard.suit << "\n\n";

    cout << "Your hand:\n";
    displayHand(playerHand);
    cout << endl;

    if (isBlackjack(playerHand)) {
        cout << "You have blackjack!\n\n";

        cout << "Dealer's complete hand:\n";
        displayHand(dealerHand);

        cout << "\nResult: " << determineResult(playerHand, dealerHand)
             << endl;

        return 0;
    }

    double initialProbability = calculateWinProbability(
        playerHand,
        dealerUpCard,
        deck,
        randomGenerator
    );

    cout << "Before making a decision:\n";
    displayProbability(initialProbability);
    cout << endl;

    bool playerFinished = false;

    while (!playerFinished) {
        int playerTotal = handValue(playerHand);

        if (playerTotal > 21) {
            cout << "\nYour hand:\n";
            displayHand(playerHand);
            cout << "\nYou busted.\n";
            playerFinished = true;
            break;
        }

        if (playerTotal == 21) {
            cout << "\nYou have 21, so you must stand.\n";
            playerFinished = true;
            break;
        }

        char choice;

        cout << "\nWould you like to hit or stand? (h/s): ";
        cin >> choice;

        if (choice == 'h' || choice == 'H') {
            Card newCard = drawCard(deck);
            playerHand.push_back(newCard);

            cout << "\nYou drew: "
                 << newCard.rank << " of "
                 << newCard.suit << endl;

            cout << "\nYour updated hand:\n";
            displayHand(playerHand);

            if (handValue(playerHand) <= 21) {
                double updatedProbability = calculateWinProbability(
                    playerHand,
                    dealerUpCard,
                    deck,
                    randomGenerator
                );

                cout << "\nAfter the hit:\n";
                displayProbability(updatedProbability);
            }
        } else if (choice == 's' || choice == 'S') {
            playerFinished = true;
        } else {
            cout << "Invalid choice. Please enter h or s.\n";
        }
    }

    if (handValue(playerHand) > 21) {
        cout << "\nDealer's hidden card was:\n";
        cout << dealerHand[0].rank << " of "
             << dealerHand[0].suit << endl;

        cout << "\nFinal result: "
             << determineResult(playerHand, dealerHand)
             << endl;

        return 0;
    }

    cout << "\nDealer reveals the hidden card:\n";
    cout << dealerHand[0].rank << " of "
         << dealerHand[0].suit << endl;

    while (handValue(dealerHand) < 17 && !deck.empty()) {
        Card dealerCard = drawCard(deck);
        dealerHand.push_back(dealerCard);

        cout << "Dealer draws: "
             << dealerCard.rank << " of "
             << dealerCard.suit << endl;
    }

    cout << "\n=====================================\n";
    cout << "              FINAL HANDS\n";
    cout << "=====================================\n\n";

    cout << "Your final hand:\n";
    displayHand(playerHand);

    cout << "\nDealer's final hand:\n";
    displayHand(dealerHand);

    cout << "\nFinal result: "
         << determineResult(playerHand, dealerHand)
         << endl;

    cout << "\nThe program used one shuffled 52-card deck.\n";
    cout << "Dealer probability was calculated using 20,000 simulations.\n";

    return 0;
}