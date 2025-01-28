#include "SpecialEvent.h"
#include "Utilities.h"
#include <iostream>





void SolarEclipse::applyEvent(std::shared_ptr<Player> player) {
    
    int effect = player->solarEclipse();

    std::cout << getSolarEclipseMessage(*player, effect) << std::endl << std::endl;
}

string SolarEclipse::getDescription() const {
    return "SolarEclipse";
}

void PotionsMerchant::applyEvent(std::shared_ptr<Player> player) {
    int potions = player->buyPotions();
    std::cout << getPotionsPurchaseMessage(*player, potions) << std::endl << std::endl;
}

string PotionsMerchant::getDescription() const
{
    return "PotionsMerchant";
}
