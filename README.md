# The Missing Piton Cup

A detective game for the terminal, written in C++.

The night before a beach volleyball final in Soufriere, Saint Lucia, the lights go out,
a storm starts, and the Piton Cup disappears. You have 12 hours to search the resort,
question the suspects and prove who took it.

## How to play

- **Search** a place to find clues (2 hours)
- **Travel** to another place (1 hour)
- **Question** a suspect to hear their story and show them clues (1 hour)
- **Read your notebook** to see every clue you've found
- **Accuse** someone, and pick the clue that proves it

You need the right person *and* the right clue. The wrong person loses the game.
The right person with a weak clue costs you 2 hours. If time runs out, you have to accuse someone.

Your score is 100, plus 10 for every hour you have left.

## How to run it

You need a C++ compiler such as g++.

```bash
g++ -std=c++11 -Iinclude src/*.cpp -o detective
./detective
```

On Windows, run `detective.exe` instead.

## Files

- `Character` - base class for everyone in the game
- `Detective` and `Suspect` - inherit from `Character`
- `Clue` - base class for evidence, with `PhysicalClue` and `Testimony`
- `Location` - a place with hidden clues
- `Case` - holds the locations, suspects and clues, and checks accusations
- `Story` - builds The Missing Piton Cup
- `Game` - the menus and main loop

## Technologies

- C++11 (`iostream`, `string`, `vector`, `map`)
- g++
- Git and GitHub
