#include "Player.h"

Player::Player(string name, Job &job, Character &character)
        : name(name), level(1), force(5), currentHP(100), maxHP(100), coins(10) {
    job.setInitValues(level, force, currentHP, maxHP, coins);
}

string Player::getName() const
{
    return name;
}

int Player::getLevel() const
{
    return level;
}

int Player::getForce() const
{
    return force;
}

int Player::getHealthPoints() const
{
    return currentHP;
}

int Player::getCoins() const
{
    return coins;
}
