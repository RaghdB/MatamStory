#include "Job.h"
#include "Player.h"

int Job::getCombatPower(int force, int level) const {
    return force + level;
}

int Warrior::getCombatPower(int force, int level) const {
    return 2 * force + level;
}



std::string Warrior::getJobName() const {
    return "Warrior";
}

std::string Archer::getJobName() const
{
    return "Archer";
}
std::string Magician::getJobName() const
{
    return "Magician";
}

int Warrior::solarEclipse(Player *player) const{
    if(player->getForce() == 0){
        return 0;
    }
    player->setForce(player->getForce() - Job::SOLAR_FORCE_AMOUNT);
    return -1 * Job::SOLAR_FORCE_AMOUNT;
}


int Archer::solarEclipse(Player *player) const{
    if (player->getForce() == 0){
        return 0;
    }
    player->setForce(player->getForce() - Job::SOLAR_FORCE_AMOUNT);
    return -1 * Job::SOLAR_FORCE_AMOUNT;
}


int Magician::solarEclipse(Player *player) const{
    player->setForce(player->getForce() + Job::SOLAR_FORCE_AMOUNT);
    return Job::SOLAR_FORCE_AMOUNT;
}


void Job::winTurn(Player* player, int loot) {
    player->levelUp();
    player->earn(loot);
}

void Warrior::winTurn(Player* player, int loot) {
    player->levelUp();
    player->earn(loot);
    player->loseHP(hpLossPerTurn);
}
