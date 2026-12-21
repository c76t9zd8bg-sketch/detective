#include "Suspect.h"
using namespace std;

Suspect::Suspect(string name, string job, string description, string alibi, Clue* testimony)
    : Character(name, description), job(job), alibi(alibi), testimony(testimony), testimonyGiven(false) {}

string Suspect::introduce() const { return name + " (" + job + "). " + description; }

string Suspect::getAlibi() const { return alibi; }

// Hands over their testimony the first time only
Clue* Suspect::giveTestimony() {
    if (testimony == NULL || testimonyGiven) return NULL;
    testimonyGiven = true;
    return testimony;
}

void Suspect::addReaction(string clueId, string reaction) { reactions[clueId] = reaction; }

string Suspect::reactTo(const Clue& clue) const {
    map<string, string>::const_iterator it = reactions.find(clue.getId());
    if (it != reactions.end()) return it->second;
    return "I don't know anything about that.";
}
