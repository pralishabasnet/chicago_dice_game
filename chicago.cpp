#include <iostream>
#include <iomanip>
#include <string> 
#include <ctime>
#include "die.h"

using namespace std;


const int MIN_PLAYERS = 1;
const int MAX_PLAYERS = 5;
const int MIN_SIDES   = 1;
const int MAX_SIDES   = 100;

int  GetIntInRange(const string& prompt, int min, int max);
void PlayChicago(int players, int sides1, int sides2);
void PrintFinalScores(const int scores[], int players);


int main() {
    srand(static_cast<unsigned>(time(nullptr))); 

    int players = GetIntInRange("Enter the number of players (1-5) => ",
                                      MIN_PLAYERS, MAX_PLAYERS);
    int sides1  = GetIntInRange("Enter the number of sides (1-100) => ",
                                      MIN_SIDES, MAX_SIDES);
    int sides2  = GetIntInRange("Enter the number of sides (1-100) => ",
                                      MIN_SIDES, MAX_SIDES);

    cout << '\n' << players << " players are using a d" << sides1
         << " and a d" << sides2 << ".\n\n";

    PlayChicago(players, sides1, sides2);
    return 0;
}


int GetIntInRange(const string& prompt, int min, int max) {
    int x;
    cout << prompt;
    cin >> x;
    while (x < min || x > max) {
        cout << "Invalid input. Please enter a number between "
             << min << " and " << max << " => ";
        cin >> x;
    }
    return x;
}


void PlayChicago(int players, int sides1, int sides2) {
    const int MIN_TARGET = 2;
    const int MAX_TARGET = sides1 + sides2;

    cout << "Targets are from " << MIN_TARGET << " to " << MAX_TARGET << ".\n\n";

    DieT dieA, dieB;
    InitDie(dieA, sides1);
    InitDie(dieB, sides2);

    int scores[MAX_PLAYERS] = {0};

    int roundNum = 1;
    for (int target = MIN_TARGET; target <= MAX_TARGET; ++target, ++roundNum) {
        cout << "Round " << roundNum << ", aiming for a target of " << target << '\n';

        for (int p = 0; p < players; ++p) {
            RollDie(dieA);
            RollDie(dieB);

            int v1  = GetDieValue(dieA);
            int v2  = GetDieValue(dieB);
            int sum = v1 + v2;

            cout << "        Player " << (p + 1)
                 << " rolls a " << setw(3) << v1
                 << " and a "   << setw(3) << v2
                 << " for a score of " << setw(3) << sum << ", ";

            if (sum == target) {
                scores[p] += sum;
                cout << "Score!\n";
            } else {
                cout << "NO Score!\n";
            }
        }
        cout << '\n';
    }

    PrintFinalScores(scores, players);
}

void PrintFinalScores(const int scores[], int players) {
    cout << "Final Scores\n";
    int best = -1;
    for (int p = 0; p < players; ++p) {
        if (scores[p] > best) best = scores[p];
    }
    for (int p = 0; p < players; ++p) {
        cout << "Player " << (p + 1) << " scores " << setw(3) << scores[p];
        if (scores[p] == best) { cout << ", winner!"; }
        cout << '\n';
    }
}
