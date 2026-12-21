#include "Case.h"
using namespace std;

Case::Case(string title, string story) : title(title), story(story), culprit(0) {}

Case::~Case() {
    for (int i = 0; i < (int)clues.size(); i++) {
        delete clues[i];
    }
}

Clue* Case::addClue(Clue* clue) {
    clues.push_back(clue);
    return clue;
}

void Case::addLocation(const Location& location) { locations.push_back(location); }
void Case::addSuspect(const Suspect& suspect) { suspects.push_back(suspect); }

void Case::setSolution(int culprit, string ending) {
    this->culprit = culprit;
    this->ending = ending;
}

string Case::getTitle() const { return title; }
string Case::getStory() const { return story; }
string Case::getEnding() const { return ending; }
string Case::getCulpritName() const { return suspects[culprit].getName(); }
vector<Location>& Case::getLocations() { return locations; }
vector<Suspect>& Case::getSuspects() { return suspects; }

// You need the right suspect AND evidence that points at them
Verdict Case::judge(int suspect, const Clue& evidence) const {
    if (suspect != culprit) return WRONG_SUSPECT;
    if (evidence.isKeyEvidence() && evidence.getPointsTo() == getCulpritName()) return SOLVED;
    return WEAK_EVIDENCE;
}
