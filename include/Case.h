#ifndef CASE_H
#define CASE_H

#include "Clue.h"
#include "Location.h"
#include "Suspect.h"
#include <string>
#include <vector>

enum Verdict { SOLVED, WEAK_EVIDENCE, WRONG_SUSPECT };

// Holds everything in one mystery. The case owns its clues and deletes them.
class Case {
private:
    std::string title;
    std::string story;
    std::vector<Location> locations;
    std::vector<Suspect> suspects;
    std::vector<Clue*> clues;
    int culprit;
    std::string ending;

    Case(const Case& other);   // no copying, so clues are only deleted once

public:
    Case(std::string title, std::string story);
    ~Case();

    Clue* addClue(Clue* clue);
    void addLocation(const Location& location);
    void addSuspect(const Suspect& suspect);
    void setSolution(int culprit, std::string ending);

    std::string getTitle() const;
    std::string getStory() const;
    std::string getEnding() const;
    std::string getCulpritName() const;
    std::vector<Location>& getLocations();
    std::vector<Suspect>& getSuspects();

    Verdict judge(int suspect, const Clue& evidence) const;
};

#endif
