#include "Character.h"
#include "Player.h"
#define HP_LIMIT 50
std::string Responsible::getCharacterName() const {
    return "Responsible";
}

int Responsible::buyPotions(Player *player) const{
    int potions = 0;
    if(player->getHealthPoints() == player->getMaxHP()){
        return potions;
    }

    while(player->getCoins() >= Character::POTION_PRICE){

        player->setHP(player->getHealthPoints() + Character::POTION);
        player->setCoins(player->getCoins() - Character::POTION_PRICE);
        potions++;
        if(player->getHealthPoints() >= player->getMaxHP()){
            player->setHP(player->getMaxHP());
            break;
        }
    }
    return potions;

}

std::string RiskTaking::getCharacterName() const{
    return "RiskTaking";
}

int RiskTaking::buyPotions(Player *player) const{
    int potions = 0;
    if (player->getHealthPoints() < HP_LIMIT && player->getCoins() >= Character::POTION_PRICE){

        player->setCoins(player->getCoins() - Character::POTION_PRICE);
        player->setHP(player->getHealthPoints() + Character::POTION);
        potions = 1;

    }
    return potions;
}
