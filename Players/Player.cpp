#include "Player.h"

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
