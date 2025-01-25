#include "Encounter.h"
#include <string> // Include this to use std::to_string
#include <Utilities.h>
#include <iostream>
using namespace std;

string Encounter::getDescription() const {
    return "(power " + to_string(this->combatPower) +
           ", loot " + to_string(this->loot) + ", damage " + to_string(this->damage) + ")";
}


string Pack::getDescription() const {
    return "Pack of " + to_string(this->members) + " members " + Encounter::getDescription();
}

Pack::Pack(int combatPower, int loot, int damage, int members): Encounter(combatPower,loot,damage)
    , members(members){
}

Snail::Snail(int combatPower, int loot, int damage) : Encounter(combatPower, loot, damage)
{
}

string Snail::getDescription() const
{
    return "Snail " + Encounter::getDescription();
}

string Slime::getDescription() const {
    return "Slime " + Encounter::getDescription();
}

Balrog::Balrog(int combatPower, int loot, int damage) : Encounter(combatPower, loot, damage){
}

string Balrog::getDescription() const
{
    return "Balrog " + Encounter::getDescription();
}

Encounter::Encounter(int combatPower, int loot, int damage) : combatPower(combatPower), loot(loot),
                                                              damage(damage) {
}

void Encounter::applyEvent(std::shared_ptr<Player> player) {
    if (player->getCombatPower() > this->combatPower) {
        player->winTurn(this->loot); // PRINT IN WIN TURN!!!!!
        std::cout << getEncounterWonMessage(*player, this->loot);
    } else {
        player->loseTurn(this->damage); // PRINT IN LOSE TURN!!!!!
        std::cout << getEncounterLostMessage(*player, this->damage);
    }
}

Slime::Slime(int combatPower, int loot, int damage) : Encounter(combatPower, loot, damage) {
}

void Balrog::applyEvent(std::shared_ptr<Player> player){
    Encounter::applyEvent(player);
    this->buff(BALROG_BUFF);
}

void Encounter::buff(int buff) {
    this->combatPower += buff;
}