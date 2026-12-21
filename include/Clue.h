#ifndef CLUE_H
#define CLUE_H

#include <string>

// Base class for evidence
class Clue {
protected:
    std::string id;
    std::string name;
    std::string description;
    bool keyEvidence;        // true if this clue proves who did it
    std::string pointsTo;    // the suspect this clue points at

public:
    Clue(std::string id, std::string name, std::string description,
         bool keyEvidence = false, std::string pointsTo = "");
    virtual ~Clue() {}

    std::string getId() const;
    std::string getName() const;
    bool isKeyEvidence() const;
    std::string getPointsTo() const;

    virtual std::string getType() const;
    virtual std::string examine() const;
};

// Something found at a location
class PhysicalClue : public Clue {
public:
    PhysicalClue(std::string id, std::string name, std::string description,
                 bool keyEvidence = false, std::string pointsTo = "");
    std::string getType() const;
    std::string examine() const;
};

// Something a suspect tells you
class Testimony : public Clue {
private:
    std::string witness;

public:
    Testimony(std::string id, std::string name, std::string witness, std::string description,
              bool keyEvidence = false, std::string pointsTo = "");
    std::string getType() const;
    std::string examine() const;
};

#endif
