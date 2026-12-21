#include "Character.h"
using namespace std;

Character::Character(string name, string description) : name(name), description(description) {}

string Character::getName() const { return name; }

string Character::introduce() const { return name + ". " + description; }
