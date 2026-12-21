#ifndef LOCATION_H
#define LOCATION_H

#include "Clue.h"
#include <string>
#include <vector>

class Location {
private:
    std::string name;
    std::string description;
    std::vector<Clue*> clues;
    bool searched;

public:
    Location(std::string name, std::string description);

    std::string getName() const;
    std::string getDescription() const;
    bool hasBeenSearched() const;
    void hideClue(Clue* clue);
    std::vector<Clue*> search();
};

#endif
