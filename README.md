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

## Desktop version (Qt)

There is now a windowed version built with Qt Widgets. The layouts are in
`gui/MainWindow.ui` and `gui/AccuseDialog.ui`, so you can open and edit them in Qt Designer
(or the Design mode in Qt Creator). The game classes in `src/` are shared with the terminal version.

![Screenshot](docs/screenshot.png)

**With Qt Creator:** File > Open File or Project, pick `CMakeLists.txt` (or `detective_gui.pro`),
choose a kit, then run the `detective_gui` target.

**From the command line:**

```bash
cmake -S . -B build
cmake --build build
./build/detective_gui
```

Works with Qt 6 or Qt 5.15. On Windows, run `windeployqt build/detective_gui.exe` to copy the
Qt DLLs next to the exe so you can share it.

## How to run the terminal version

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
- `Game` - the menus and main loop for the terminal version
- `gui/MainWindow` - the Qt window (same rules as `Game`, with buttons instead of typed menus)
- `gui/AccuseDialog` - the pop-up for choosing a suspect and a clue

## Technologies

- C++11 (`iostream`, `string`, `vector`, `map`)
- Qt Widgets, Qt Designer and CMake for the desktop version
- g++
- Git and GitHub
