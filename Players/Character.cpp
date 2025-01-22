#include "Character.h"
#include "Player.h"
#define HP_LIMIT 50
std::string Responsible::getCharacterName() const {
    return "Responsible";
}

void Responsible::buyPotions(Player *player) const{

    if(player->getHealthPoints() == player->getMaxHP()){
        return;
    }

    while(player->getCoins() >= Character::POTION_PRICE){

        player->setHP(player->getHealthPoints() + Character::POTION);
        player->setCoins(player->getCoins() - Character::POTION_PRICE);

        if(player->getHealthPoints() >= player->getMaxHP()){
            player->setHP(player->getMaxHP());
            break;
        }
    }
    return;

}

std::string RiskTaking::getCharacterName() const
{
    return "RiskTaking";
}
void RiskTaking::buyPotions(Player *player) const{

    if (player->getHealthPoints() < HP_LIMIT && player->getCoins() >= Character::POTION_PRICE){

        player->setCoins(player->getCoins() - Character::POTION_PRICE);
        player->setHP(player->getHealthPoints() + Character::POTION);

    }
    return;
}
std::string Character::getCharacterName() const
{
    return "No Character Set";
}
