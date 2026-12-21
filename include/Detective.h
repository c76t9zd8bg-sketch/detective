#ifndef DETECTIVE_H
#define DETECTIVE_H

#include "Character.h"
#include "Clue.h"
#include <vector>

class Detective : public Character {
private:
    std::vector<Clue*> notebook;
    int hoursLeft;
    int location;

public:
    Detective(std::string name, int hours);

    std::string introduce() const;
    bool addClue(Clue* clue);
    const std::vector<Clue*>& getNotebook() const;

    int getHoursLeft() const;
    bool spendHours(int hours);
    int getLocation() const;
    void moveTo(int newLocation);
};

#endif
