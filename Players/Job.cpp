#include "Job.h"
#include "Player.h"

int Job::getCombatPower(int force, int level) const {
    return force + level;
}

int Warrior::getCombatPower(int force, int level) const {
    return 2 * force + level;
}

void Job::setInitValues(unsigned int &level, unsigned int &force, unsigned int &currentHP,
                        unsigned int &maxHP, unsigned int &coins) const {
}

void Archer::setInitValues(unsigned int &level, unsigned int &force, unsigned int &currentHP,
                           unsigned int &maxHP, unsigned int &coins) const {
    coins = 20;
}

void Warrior::setInitValues(unsigned int &level, unsigned int &force, unsigned int &currentHP,
                            unsigned int &maxHP, unsigned int &coins) const {
    maxHP = 150;
    currentHP = maxHP;
}

std::string Warrior::getJobName() const {
    return "Warrior";
}

void Warrior::solarEclipse(Player *player) const{
    player->setForce(player->getForce() - Job::SOLAR_FORCE_AMOUNT);
}

std::string Archer::getJobName() const {
    return "Archer";
}

void Archer::solarEclipse(Player *player) const{
    player->setForce(player->getForce() - Job::SOLAR_FORCE_AMOUNT);
}

std::string Magician::getJobName() const {
    return "Magician";
}

void Magician::solarEclipse(Player *player) const{
    player->setForce(player->getForce() + Job::SOLAR_FORCE_AMOUNT);
}

std::string Job::getJobName() const {
    return "No Job Set";
}

void Job::winTurn(Player* player, int loot) {
    player->levelUp();
    player->earn(loot);
}

void Warrior::winTurn(Player* player, int loot) override {
    player->levelUp();
    player->earn(loot);
    player->loseHP(hpLossPerTurn);
}
