#include "Location.h"
using namespace std;

Location::Location(string name, string description) : name(name), description(description), searched(false) {}

string Location::getName() const { return name; }
string Location::getDescription() const { return description; }
bool Location::hasBeenSearched() const { return searched; }

void Location::hideClue(Clue* clue) { clues.push_back(clue); }

// The first search finds every clue; searching again finds nothing new
vector<Clue*> Location::search() {
    if (searched) return vector<Clue*>();
    searched = true;
    return clues;
}
