#include "Encounter.h"
#include <string> // Include this to use std::to_string

using namespace std;

string Encounter::getDescription() const {
    return "(power " + to_string(this->combatPower) +
           ", loot " + to_string(this->loot) + ", damage " + to_string(this->damage) + ")";
}


string Pack::getDescription() const {
    return "Pack of " + to_string(this->members) + " members " + Encounter::getDescription();
}


string Snail::getDescription() const {
    return "Snail " + Encounter::getDescription();
}


string Slime::getDescription() const {
    return "Slime " + Encounter::getDescription();
}


string Balrog::getDescription() const {
    return "Balrog " + Encounter::getDescription();
}

Encounter::Encounter(int combatPower, int loot, int damage) : combatPower(combatPower), loot(loot),
                                                              damage(damage) {
}

void Encounter::applyEvent(std::shared_ptr<Player> player) const{
    if (player->getCombatPower()> this->combatPower) {
        player->winRound(this->loot);
        // PRINT ??!!
    }
    else {
        player->loseRound(this->damage);
        // PRINT ??!!

    }
}

Slime::Slime(int combatPower, int loot, int damage) : Encounter(combatPower, loot, damage) {
}
