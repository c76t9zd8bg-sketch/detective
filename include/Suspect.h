#ifndef SUSPECT_H
#define SUSPECT_H
#include "Character.h"
#include "Clue.h"
#include <map>
#include <string>

class Suspect : public Character {
private:
    std::string job;
    std::string alibi;
    Clue* testimony;        // what they tell you, or NULL
    bool testimonyGiven;
    std::map<std::string, std::string> reactions;   // clue id -> reaction

public:
    Suspect(std::string name, std::string job, std::string description,
            std::string alibi, Clue* testimony = NULL);

    std::string introduce() const;
    std::string getAlibi() const;
    Clue* giveTestimony();
    void addReaction(std::string clueId, std::string reaction);
    std::string reactTo(const Clue& clue) const;
};

#endif