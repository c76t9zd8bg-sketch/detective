#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

// Base class for the detective and the suspects
class Character {
protected:
    std::string name;
    std::string description;

public:
    Character(std::string name, std::string description);
    virtual ~Character() {}

    std::string getName() const;
    virtual std::string introduce() const;
};

#endif
