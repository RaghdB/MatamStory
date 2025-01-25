#include "SpecialEvent.h"
#include "Utilities.h"





void SolarEclipse::applyEvent(std::shared_ptr<Player> player) {
    int effect = player->solarEclipse();
    getSolarEclipseMessage(*player, effect);
}

string SolarEclipse::getDescription() const
{
    return "SolarEclipse";
}

void PotionsMerchant::applyEvent(std::shared_ptr<Player> player) {
    int potions = player->buyPotions();
    getPotionsPurchaseMessage(*player, potions);
}

string PotionsMerchant::getDescription() const
{
    return "PotionsMerchant";
}
