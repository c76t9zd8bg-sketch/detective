#include "Game.h"
#include "Story.h"
#include <iostream>
#include <stdexcept>
using namespace std;

const int WIDTH = 72;

// Terminal styles (ANSI escape codes)
const string RESET  = "\033[0m";
const string BOLD   = "\033[1m";
const string CYAN   = "\033[1;36m";
const string YELLOW = "\033[1;33m";
const string GREEN  = "\033[1;32m";
const string RED    = "\033[1;31m";
const string DIM    = "\033[2m";
const int SEARCH_COST = 2;
const int TRAVEL_COST = 1;
const int QUESTION_COST = 1;
const int WRONG_EVIDENCE_PENALTY = 2;

Game::Game() : theCase(NULL), detective(NULL), casesSolved(0), bestScore(0) {}

Game::~Game() { endCase(); }

// Frees the current case and detective
void Game::endCase() {
    delete detective;
    delete theCase;
    detective = NULL;
    theCase = NULL;
}

// ---------------- Input ----------------

string Game::readLine(string prompt) {
    cout << prompt;
    string text;
    if (!getline(cin, text)) throw runtime_error("input closed");
    return text;
}

// Reads a whole number between min and max, asking again until it gets one
int Game::readNumber(int min, int max) {
    while (true) {
        string text = readLine("\n" + style("Choose an option: ", BOLD));
        bool allDigits = text.length() > 0 && text.length() < 10;
        for (int i = 0; i < (int)text.length(); i++) {
            if (text[i] < '0' || text[i] > '9') allDigits = false;
        }
        if (allDigits) {
            int number = stoi(text);
            if (number >= min && number <= max) return number;
        }
        cout << style("  Please enter a number from " + to_string(min) + " to " + to_string(max) + ".", RED) << endl;
    }
}

// Shows a numbered list and returns the chosen position, or -1 for the back option
int Game::chooseFrom(const vector<string>& options, string backOption) {
    for (int i = 0; i < (int)options.size(); i++) {
        cout << "  " << style(to_string(i + 1) + ".", CYAN) << " " << options[i] << endl;
    }
    int last = options.size();
    if (backOption != "") {
        last++;
        cout << "  " << style(to_string(last) + ".", CYAN) << " " << style(backOption, DIM) << endl;
    }
    int choice = readNumber(1, last);
    if (backOption != "" && choice == last) return -1;
    return choice - 1;
}

void Game::waitForEnter() { readLine("\n" + style("Press Enter to continue...", DIM)); }

// ---------------- Output ----------------

string Game::style(string text, string code) { return code + text + RESET; }

// Length of text as it appears on screen, ignoring the style codes
int Game::visibleLength(const string& text) {
    int length = 0;
    bool inCode = false;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '\033') inCode = true;
        else if (inCode && text[i] == 'm') inCode = false;
        else if (!inCode) length++;
    }
    return length;
}

void Game::line(char symbol) {
    for (int i = 0; i < WIDTH; i++) cout << symbol;
    cout << endl;
}

void Game::heading(string title, string colour) {
    cout << endl;
    line('=');
    cout << "  " << style(title, colour) << endl;
    line('=');
}

// Prints text word by word, starting a new line before it gets too wide.
// Wrapped lines start with 'indent' spaces so lists line up neatly.
void Game::print(string text, int indent) {
    string padding(indent, ' ');
    while (true) {
        size_t newline = text.find('\n');
        string paragraph = (newline == string::npos) ? text : text.substr(0, newline);

        string current = "";
        int currentLength = 0;
        size_t start = 0;
        while (start <= paragraph.length()) {
            size_t space = paragraph.find(' ', start);
            if (space == string::npos) space = paragraph.length();
            string word = paragraph.substr(start, space - start);
            int wordLength = visibleLength(word);

            if (currentLength > 0 && currentLength + 1 + wordLength > WIDTH) {
                cout << current << endl;
                current = padding + word;
                currentLength = indent + wordLength;
            } else {
                if (currentLength > 0 || start > 0) { current += " "; currentLength++; }
                current += word;
                currentLength += wordLength;
            }
            start = space + 1;
        }
        cout << current << endl;

        if (newline == string::npos) break;
        text = text.substr(newline + 1);
    }
}

// ---------------- Main menu ----------------

void Game::run() {
    try {
        heading("DETECTIVE MYSTERY", CYAN);
        print("Welcome to the agency. Every case has a culprit, a motive and a trail of clues. "
              "Your job is to follow the trail and prove who did it.");

        while (true) {
            heading("MAIN MENU", CYAN);
            cout << "Cases solved: " << style(to_string(casesSolved), BOLD) << "   Best score: " << style(to_string(bestScore), BOLD) << endl << endl;
            vector<string> options;
            options.push_back("Play case: The Missing Piton Cup");
            options.push_back("How to play");
            int choice = chooseFrom(options, "Exit");

            if (choice == -1) {
                cout << endl << "The agency closes for the night. Goodbye, detective." << endl;
                return;
            }
            if (choice == 0) playCase();
            else showHowToPlay();
        }
    } catch (runtime_error&) {
        endCase();
        cout << endl << endl << "Input closed. Goodbye, detective." << endl;
    }
}

void Game::showHowToPlay() {
    heading("HOW TO PLAY", CYAN);
    print("You have 12 hours to solve the case.\n"
          "- Searching a place takes 2 hours and reveals any clues hidden there.\n"
          "- Travelling to another place takes 1 hour.\n"
          "- Questioning a suspect takes 1 hour. You hear their story and can show them a clue.\n"
          "- Your notebook keeps every clue you find. Reading it is free.\n"
          "- To win, accuse the right suspect AND present the clue that proves it.\n"
          "The wrong suspect loses the case. The right suspect with a weak clue costs 2 hours. "
          "When time runs out you must accuse someone.");
    waitForEnter();
}

// ---------------- Playing a case ----------------

void Game::playCase() {
    theCase = createPitonCup();
    string name = readLine("\nWhat is your name, detective? ");
    if (name == "") name = "Holmes";
    detective = new Detective(name, 12);
    showCaseFile();

    bool finished = false;
    while (!finished) {
        if (detective->getHoursLeft() <= 0) {
            heading("TIME IS UP", RED);
            print("The police want an answer now. You must name the culprit.");
            finished = accuse(true);
            continue;
        }

        showLocation();
        vector<string> actions;
        actions.push_back("Search this place (2 hours)");
        actions.push_back("Travel somewhere else (1 hour)");
        actions.push_back("Question a suspect (1 hour)");
        actions.push_back("Read your notebook (free)");
        actions.push_back("Read the case file (free)");
        actions.push_back("Make an accusation");
        cout << endl;
        int choice = chooseFrom(actions, "Leave the case");

        if (choice == 0) search();
        else if (choice == 1) travel();
        else if (choice == 2) question();
        else if (choice == 3) showNotebook();
        else if (choice == 4) showCaseFile();
        else if (choice == 5) finished = accuse(false);
        else finished = true;
    }
    endCase();
}

void Game::showCaseFile() {
    heading("CASE FILE: " + theCase->getTitle(), CYAN);
    print(theCase->getStory());
    cout << endl << style("People involved:", BOLD) << endl;

    // The detective and the suspects are all Characters, so introduce()
    // runs the right version for each one (polymorphism)
    vector<Character*> people;
    people.push_back(detective);
    vector<Suspect>& suspects = theCase->getSuspects();
    for (int i = 0; i < (int)suspects.size(); i++) people.push_back(&suspects[i]);
    for (int i = 0; i < (int)people.size(); i++) {
        // Make the person's name bold inside their introduction
        string intro = people[i]->introduce();
        string name = people[i]->getName();
        size_t at = intro.find(name);
        if (at != string::npos) intro.replace(at, name.length(), style(name, YELLOW));
        print("  * " + intro, 4);
    }
    waitForEnter();
}

void Game::showLocation() {
    Location& here = theCase->getLocations()[detective->getLocation()];
    cout << endl;
    line('=');
    cout << "  " << style(here.getName(), CYAN)
         << "   |   Hours left: " << style(to_string(detective->getHoursLeft()), BOLD)
         << "   |   Clues: " << style(to_string(detective->getNotebook().size()), BOLD) << endl;
    line('=');
    print(here.getDescription());
    if (here.hasBeenSearched()) cout << style("(You have already searched here.)", DIM) << endl;
}

void Game::search() {
    Location& here = theCase->getLocations()[detective->getLocation()];
    if (here.hasBeenSearched()) {
        cout << endl << "You've already searched " << here.getName() << ". No time spent." << endl;
        waitForEnter();
        return;
    }
    if (!detective->spendHours(SEARCH_COST)) {
        cout << endl << "There isn't enough time left to search." << endl;
        waitForEnter();
        return;
    }

    vector<Clue*> found = here.search();
    cout << endl;
    line('-');
    if (found.empty()) cout << "You search carefully but find nothing useful." << endl;
    else cout << "You found " << found.size() << (found.size() == 1 ? " clue:" : " clues:") << endl;
    for (int i = 0; i < (int)found.size(); i++) {
        detective->addClue(found[i]);
        cout << endl << style("[" + found[i]->getType() + "] " + found[i]->getName(), GREEN) << endl;
        print(found[i]->examine());
    }
    waitForEnter();
}

void Game::travel() {
    vector<Location>& locations = theCase->getLocations();
    vector<string> names;
    for (int i = 0; i < (int)locations.size(); i++) {
        string label = locations[i].getName();
        if (i == detective->getLocation()) label += " (you are here)";
        else if (locations[i].hasBeenSearched()) label += " (searched)";
        names.push_back(label);
    }

    cout << endl << style("Where do you want to go?", BOLD) << endl;
    int choice = chooseFrom(names, "Stay here");
    if (choice < 0 || choice == detective->getLocation()) return;
    detective->spendHours(TRAVEL_COST);
    detective->moveTo(choice);
}

void Game::question() {
    vector<Suspect>& suspects = theCase->getSuspects();
    vector<string> names;
    for (int i = 0; i < (int)suspects.size(); i++) names.push_back(suspects[i].getName());

    cout << endl << style("Who do you want to question?", BOLD) << endl;
    int choice = chooseFrom(names, "Back");
    if (choice < 0) return;
    if (!detective->spendHours(QUESTION_COST)) {
        cout << "There isn't enough time left for an interview." << endl;
        waitForEnter();
        return;
    }

    Suspect& suspect = suspects[choice];
    heading("Interview: " + suspect.getName(), YELLOW);
    print(suspect.introduce());
    cout << endl;
    print(style(suspect.getName() + ":", YELLOW) + " \"" + suspect.getAlibi() + "\"");

    Clue* testimony = suspect.giveTestimony();
    if (testimony != NULL) {
        cout << endl;
        print(testimony->examine());
        detective->addClue(testimony);
        cout << style("(Added to your notebook: " + testimony->getName() + ")", GREEN) << endl;
    }

    const vector<Clue*>& notebook = detective->getNotebook();
    if (notebook.empty()) {
        waitForEnter();
        return;
    }
    vector<string> clueNames;
    for (int i = 0; i < (int)notebook.size(); i++) clueNames.push_back(notebook[i]->getName());
    cout << endl << style("Show them a clue?", BOLD) << endl;
    int clue = chooseFrom(clueNames, "No thanks");
    if (clue >= 0) {
        cout << endl;
        print(style(suspect.getName() + ":", YELLOW) + " \"" + suspect.reactTo(*notebook[clue]) + "\"");
        waitForEnter();
    }
}

void Game::showNotebook() {
    heading("NOTEBOOK", CYAN);
    const vector<Clue*>& notebook = detective->getNotebook();
    if (notebook.empty()) cout << "No clues yet. Try searching a place or questioning a suspect." << endl;
    for (int i = 0; i < (int)notebook.size(); i++) {
        cout << endl << style(to_string(i + 1) + ". [" + notebook[i]->getType() + "] " + notebook[i]->getName(), GREEN) << endl;
        print(notebook[i]->examine(), 3);
    }
    waitForEnter();
}

// ---------------- Accusing ----------------

bool Game::accuse(bool forced) {
    const vector<Clue*>& notebook = detective->getNotebook();
    if (notebook.empty()) {
        if (!forced) {
            cout << endl << "You have no evidence yet. You can't accuse anyone without proof." << endl;
            waitForEnter();
            return false;
        }
        print("With no evidence at all, the case falls apart.");
        showResult(false);
        return true;
    }

    vector<Suspect>& suspects = theCase->getSuspects();
    vector<string> names;
    for (int i = 0; i < (int)suspects.size(); i++) names.push_back(suspects[i].getName());
    cout << endl << style("Who is responsible?", BOLD) << endl;
    int who = chooseFrom(names, forced ? "" : "Not yet, keep investigating");
    if (who < 0) return false;

    vector<string> clueNames;
    for (int i = 0; i < (int)notebook.size(); i++) clueNames.push_back(notebook[i]->getName());
    cout << endl << style("Which clue proves it?", BOLD) << endl;
    int which = chooseFrom(clueNames, "");

    Verdict verdict = theCase->judge(who, *notebook[which]);
    if (verdict == SOLVED) {
        heading("CASE CLOSED", GREEN);
        print("You point at " + style(names[who], YELLOW) + " and present your evidence: " + style(notebook[which]->getName(), GREEN)
              + ". The room goes silent. It's over.");
        showResult(true);
        return true;
    }
    if (verdict == WEAK_EVIDENCE) {
        cout << endl;
        line('-');
        print("Your instinct about " + names[who] + " feels right, but \"" + notebook[which]->getName()
              + "\" doesn't prove it. The police let them go for now.");
        if (forced || detective->getHoursLeft() <= WRONG_EVIDENCE_PENALTY) {
            print("There is no time left to build a better case.");
            showResult(false);
            return true;
        }
        detective->spendHours(WRONG_EVIDENCE_PENALTY);
        cout << "You lose " << WRONG_EVIDENCE_PENALTY << " hours. Find stronger proof." << endl;
        waitForEnter();
        return false;
    }
    heading("WRONG SUSPECT", RED);
    print(names[who] + " is arrested, but the real culprit slips away.");
    showResult(false);
    return true;
}

void Game::showResult(bool solved) {
    cout << endl;
    if (solved) {
        int score = 100 + detective->getHoursLeft() * 10;
        casesSolved++;
        if (score > bestScore) bestScore = score;

        string rank = "Rookie";
        if (score >= 160) rank = "Legendary Detective";
        else if (score >= 130) rank = "Senior Inspector";
        else if (score >= 110) rank = "Detective";

        cout << style("Score: ", BOLD) << score << " (100 for solving + 10 for each hour left)" << endl;
        cout << style("Rank: ", BOLD) << style(rank, YELLOW) << endl << endl;
    } else {
        cout << "The culprit was " << style(theCase->getCulpritName(), RED) << "." << endl << endl;
    }
    print(style("What really happened: ", BOLD) + theCase->getEnding());
    waitForEnter();
}
