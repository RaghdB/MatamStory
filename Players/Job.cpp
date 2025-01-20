#include "Job.h"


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

std::string Archer::getJobName() const {
    return "Archer";
}

std::string Magician::getJobName() const {
    return "Magician";
}

std::string Job::getJobName() const {
    return "No Job Set";
}
