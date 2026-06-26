# Chicago Dice Game (with Fairness Testing)

A C++ console implementation of the dice game **Chicago** for 1–5 players, built around a reusable die module — plus a statistical test harness that verifies the dice are actually fair.

## The Game

Players roll two dice across a series of rounds. Each round has a target (2 up to the maximum possible total). On their turn, a player rolls both dice; if the sum equals the round's target, they score those points. After all rounds, the highest score wins. Dice sizes are configurable (any value from a d2 to a d100).

## What Makes It More Than a Game

The interesting part is the **die module** (`die.h` / `die.cpp`) and its test driver (`dieTest.cpp`). Each die carries its own seeded random state, so two dice roll independently rather than sharing a global sequence. To prove that actually works, `dieTest` runs two checks:

- **Independence test** — rolls A-then-B and B-then-A and confirms the sequences are reproducible from their seeds.
- **Uniformity test** — rolls each die size up to a million times and reports the percentage distribution across all faces, confirming the rolls are evenly spread.

## Features

- Reusable `DieT` struct with its own seeded PRNG (independent dice)
- Clean separation: die module, game logic (`chicago.cpp`), and test harness (`dieTest.cpp`)
- Input validation on player count and dice sizes
- Statistical verification of randomness (independence + uniform distribution)

## Build & Run

```bash
make              # builds chicago and dieTest

./chicago         # play the game (prompts for players and dice sizes)
./dieTest         # run the fairness tests
```

## Example

```
2 players are using a d6 and a d6.
Targets are from 2 to 12.

Round 1, aiming for a target of 2
        Player 1 rolls a   1 and a   3 for a score of   4, NO Score!
        Player 2 rolls a   2 and a   5 for a score of   7, NO Score!
```

## What I Learned

- Designing a small reusable module (the die) with its own encapsulated state
- Giving each die an independent seeded random stream
- Writing a test harness to statistically verify randomness rather than assuming it
- Separating game logic, data types, and tests into different files

---

*Built as a C++ class project.*
