#include "SpecialEvent.h"

void SolarEclipse::applyEvent(std::shared_ptr<Player> player) {
    player->solarEclipse();
}

string SolarEclipse::getDescription() const
{
    return "SolarEclipse";
}

void PotionsMerchant::applyEvent(std::shared_ptr<Player> player) {
    player->buyPotions();
}

string PotionsMerchant::getDescription() const
{
    return "PotionsMerchant";
}
