#include "Encounter.h"
#include <string> // Include this to use std::to_string
#include <Utilities.h>
#include <iostream>
#include <memory>
using namespace std;

string Encounter::getDescription() const {
    return "(power " + to_string(this->combatPower) +
           ", loot " + to_string(this->loot) + ", damage " + to_string(this->damage) + ")";
}


string Pack::getDescription() const {
    return "Pack of " + to_string(this->pack.size()) + " members " + Encounter::getDescription();
}

void Pack::addToPack(std::unique_ptr<Encounter> item){
    this->pack.push_back(std::move(item));
}

void Pack::applyEvent(std::shared_ptr<Player> player){

    if(player->getCombatPower() >  this->combatPower){
        player->winTurn(this->loot);
        std::cout << getEncounterWonMessage(*player, this->loot) << std::endl << std::endl;
    }else{
        player->loseTurn(this->damage); // PRINT IN LOSE TURN!!!!!
        std::cout << getEncounterLostMessage(*player, this->damage) << std::endl << std::endl;
    }
    for(auto it = this->pack.begin(); it != this->pack.end(); ++it){
        //change this
        (*it)->buff();
    }
}

Pack::Pack(int combatPower, int loot, int damage): Encounter(combatPower,loot,damage){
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
        std::cout << getEncounterWonMessage(*player, this->loot) << std::endl << std::endl;
    } else {
        player->loseTurn(this->damage); // PRINT IN LOSE TURN!!!!!
        std::cout << getEncounterLostMessage(*player, this->damage) << std::endl << std::endl;
    }
}

Slime::Slime(int combatPower, int loot, int damage) : Encounter(combatPower, loot, damage) {
}

void Balrog::applyEvent(std::shared_ptr<Player> player){
    Encounter::applyEvent(player);
    this->buff();
}

void Balrog::buff(){
    this->combatPower += BALROG_BUFF;
}

void Encounter::buff() {
    this->combatPower += NO_BUFF;
}