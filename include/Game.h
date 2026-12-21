#ifndef GAME_H
#define GAME_H

#include "Case.h"
#include "Detective.h"
#include <string>
#include <vector>

class Game {
private:
    Case* theCase;
    Detective* detective;
    int casesSolved;
    int bestScore;

    // Input
    int readNumber(int min, int max);
    int chooseFrom(const std::vector<std::string>& options, std::string backOption);
    std::string readLine(std::string prompt);
    void waitForEnter();

    // Output
    std::string style(std::string text, std::string code);
    int visibleLength(const std::string& text);
    void line(char symbol);
    void heading(std::string title, std::string colour);
    void print(std::string text, int indent = 0);

    // Screens and actions
    void showHowToPlay();
    void playCase();
    void showCaseFile();
    void showLocation();
    void search();
    void travel();
    void question();
    void showNotebook();
    bool accuse(bool forced);   // returns true when the case is over
    void showResult(bool solved);
    void endCase();

public:
    Game();
    ~Game();
    void run();
};

#endif
