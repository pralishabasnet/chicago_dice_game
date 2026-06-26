#include <iostream>
#include <iomanip>
#include <ctime>
#include <string>
#include "die.h"

using namespace std;

void DoInspectionTest(const string& title, DieT a, DieT b);
void DoIndependenceTest(DieT aStart, DieT bStart);
void DoUniformTestForNSides(int sides, long trials);
void DoUniformSweep();

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    DieT dieA;
    DieT dieB;
    InitDie(dieA, 6);
    InitDie(dieB, 6);

    cout << "Visual Inspection Test" << endl;
    cout << "Rolling A then B:" << endl;
    DoInspectionTest("", dieA, dieB);

    cout << "Rolling B then A:" << endl;
    DoInspectionTest("", dieB, dieA);

    DoIndependenceTest(dieA, dieB);
    DoUniformSweep();

    return 0;
}

void DoInspectionTest(const string& title, DieT a, DieT b) {
    cout << title << endl;

    cout << setw(20) << " " << setw(20) << "A" << setw(20) << "B" << endl;
    for (int i = 0; i < 10; ++i) {
        RollDie(a);
        RollDie(b);
        cout << setw(20) << "" << setw(20) << GetDieValue(a) << setw(20) << GetDieValue(b) << endl;
    }
    cout << endl;
}

const int VALUE = 1000;
void DoIndependenceTest(DieT aStart, DieT bStart) {
    cout << "Independence Test" << endl;

    cout << "    Rolling A then B " << VALUE << " times." << endl;
    int aFirst[VALUE];
    int bFirst[VALUE];

    DieT a = aStart;
    DieT b = bStart;

    for (int i = 0; i < VALUE; ++i) {
        RollDie(a);
        aFirst[i] = GetDieValue(a);

        RollDie(b);
        bFirst[i] = GetDieValue(b);
    }

    cout << "    Rolling B then A " << VALUE << " times." << endl;
    int aSecond[VALUE];
    int bSecond[VALUE];

    a = aStart;
    b = bStart;

    for (int i = 0; i < VALUE; ++i) {
        RollDie(b);
        bSecond[i] = GetDieValue(b);

        RollDie(a);
        aSecond[i] = GetDieValue(a);
    }

    int diff = 0;
    for (int i = 0; i < VALUE; ++i) {
        if (aFirst[i] != aSecond[i] || bFirst[i] != bSecond[i]) {
            ++diff;
        }
    }

    if (diff == 0) {
        cout << "    Comparing the results ... They are the same!" << endl;
    } else {
        cout << "    Comparing the results ... They differ in " << diff << " places!" << endl;
    }
    cout << endl;
}

void DoUniformTestForNSides(int sides, long trials) {
    long counts[101];
    for (int i = 0; i < 101; ++i) 
        counts[i] = 0;

    DieT d;
    InitDie(d, sides);

    for (long i = 0; i < trials; ++i) {
        RollDie(d);
        int face = GetDieValue(d);
        if (face >= 1 && face <= sides) {
            counts[face] ++;
        }
    }

    cout << "A " << sides << " sided die was rolled " << trials << " times. The results were:" << endl;

    for (int face = 1; face <= sides; ++face) {
     
        long numerator = counts[face] * 1000L;
        long percent = (numerator + trials / 2) / trials; 
        long whole = percent / 10;
        long dec   = percent % 10;  

        cout << setw(20) << counts[face]
             << setw(10) << whole << '.' << dec << "%\n";
    }
}

void DoUniformSweep() {
    cout << "Uniform Test" << endl;
    const long TRIALS = 1000000L;
    for (int n = 2; n <= 20; ++n) {
        DoUniformTestForNSides(n, TRIALS);
    }
}

