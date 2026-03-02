#include <iostream>
#include <string>
#include <random>
#include <algorithm>
using namespace std;

enum class Move { Rock, Paper, Scissors, Invalid };

Move parseMove(const string& input) {
    string s = input;
    ranges::transform(s, s.begin(), ::tolower);

    if (s == "r" || s == "rock") return Move::Rock;
    if (s == "p" || s == "paper") return Move::Paper;
    if (s == "s" || s == "scissors") return Move::Scissors;

    return Move::Invalid;
}

// Converting Move to string
string moveToString(Move m) {
    switch (m) {
        case Move::Rock: return "Rock";
        case Move::Paper: return "Paper";
        case Move::Scissors: return "Scissors";
        default: return "Invalid";
    }
}

// Random computer move
Move getComputerMove(mt19937& rng) {
    uniform_int_distribution<int> dist(0, 2);
    int r = dist(rng);
    return static_cast<Move>(r);
}

// Determine winner: 1 = player wins, -1 = computer wins, 0 = tie
int determineOutcome(Move p, Move c) {
    if (p == c) return 0;

    if ((p == Move::Rock && c == Move::Scissors) ||
        (p == Move::Paper && c == Move::Rock) ||
        (p == Move::Scissors && c == Move::Paper))
        return 1;

    return -1;
}

// Play one round
int playRound(mt19937& rng) {
    string input;
    Move playerMove = Move::Invalid;

    while (playerMove == Move::Invalid) {
        cout << "Enter your move (R/P/S or rock/paper/scissors): ";
        cin >> input;
        playerMove = parseMove(input);

        if (playerMove == Move::Invalid)
            cout << "Invalid input. Try again.\n";
    }

    Move compMove = getComputerMove(rng);

    cout << "You chose: " << moveToString(playerMove) << "\n";
    cout << "Computer chose: " << moveToString(compMove) << "\n";

    int result = determineOutcome(playerMove, compMove);

    if (result == 1) cout << "You win this round!\n";
    else if (result == -1) cout << "Computer wins this round!\n";
    else cout << "It's a tie!\n";

    return result;
}

// Play a best-of-(whatever number you choose) series
void playSeries(int N, mt19937& rng) {
    int needed = (N / 2) + 1;
    int playerWins = 0, compWins = 0, ties = 0;

    cout << "\nStarting best-of-" << N << " series...\n";

    while (playerWins < needed && compWins < needed) {
        int result = playRound(rng);

        if (result == 1) playerWins++;
        else if (result == -1) compWins++;
        else ties++;

        cout << "Score — You: " << playerWins
             << " | Computer: " << compWins
             << " | Ties: " << ties << "\n\n";
    }

    cout << "Final Series Result:\n";
    cout << "You: " << playerWins << " | Computer: " << compWins << " | Ties: " << ties << "\n";

    if (playerWins > compWins) cout << "🎉 You win the series!\n";
    else cout << "💻 Computer wins the series!\n";
}

// Menu
void showMenu() {
    cout << "\n=== Rock–Paper–Scissors ===\n";
    cout << "1. Play best-of-N series\n";
    cout << "2. View rules\n";
    cout << "3. Exit\n";
}

void showRules() {
    cout << "\n--- Rules ---\n";
    cout << "Rock beats Scissors\n";
    cout << "Paper beats Rock\n";
    cout << "Scissors beats Paper\n";
    cout << "Same move = tie\n\n";
}

int main() {
    random_device rd;
    mt19937 rng(rd());

    while (true) {
        showMenu();
        int choice;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int N;
            cout << "Enter an odd number (3, 5, 7...): ";
            cin >> N;

            while (N % 2 == 0 || N <= 1) {
                cout << "Invalid. Enter an odd number greater than 1: ";
                cin >> N;
            }

            playSeries(N, rng);
        }
        else if (choice == 2) {
            showRules();
        }
        else if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid menu choice.\n";
        }
    }

    return 0;
}