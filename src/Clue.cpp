#include "Clue.h"
using namespace std;

Clue::Clue(string id, string name, string description, bool keyEvidence, string pointsTo)
    : id(id), name(name), description(description), keyEvidence(keyEvidence), pointsTo(pointsTo) {}

string Clue::getId() const { return id; }
string Clue::getName() const { return name; }
bool Clue::isKeyEvidence() const { return keyEvidence; }
string Clue::getPointsTo() const { return pointsTo; }

string Clue::getType() const { return "Clue"; }
string Clue::examine() const { return description; }

PhysicalClue::PhysicalClue(string id, string name, string description, bool keyEvidence, string pointsTo)
    : Clue(id, name, description, keyEvidence, pointsTo) {}

string PhysicalClue::getType() const { return "Evidence"; }
string PhysicalClue::examine() const { return "You look closely: " + description; }

Testimony::Testimony(string id, string name, string witness, string description, bool keyEvidence, string pointsTo)
    : Clue(id, name, description, keyEvidence, pointsTo), witness(witness) {}

string Testimony::getType() const { return "Testimony"; }
string Testimony::examine() const { return witness + " said: \"" + description + "\""; }
