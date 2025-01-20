#include "Player.h"

Player::Player(string name, Job *job, Character *character)
    : name(name), level(1), force(5), currentHP(100), maxHP(100), coins(10), job(job),
      character(character) {
    job->setInitValues(level, force, currentHP, maxHP, coins);
}

string Player::getName() const {
    return name;
}

int Player::getLevel() const {
    return level;
}

int Player::getForce() const {
    return force;
}

int Player::getHealthPoints() const {
    return currentHP;
}

int Player::getMaxHP() const // THIS NEEDS TO BE DELETED I THINK
{
    // THIS NEEDS TO BE DELETED I THINK
    return maxHP; // THIS NEEDS TO BE DELETED I THINK
} // THIS NEEDS TO BE DELETED I THINK

int Player::getCoins() const {
    return coins;
}

/**
 * Gets the description of the player
 *
 * @return - description of the player
 */
string Player::getDescription() const {
    return name + ", " + this->job->getJobName() + " with " + this->character->getCharacterName() +
           " character (level " + std::to_string(level) + ", force " + std::to_string(force) + ")";
}

void Player::STATS_TEST() const {
    std::cout << "NAME: " << this->getName() << ", Level: " << this->getLevel() << ", Force: " <<
            this->getForce() << ", HP: " << this->getHealthPoints() << ", MAX HP: " << this->
            getMaxHP() << ", Coins: " << this->getCoins() << ", job: " << this->job->getJobName() <<
            ", Character: " << this->character->getCharacterName() << std::endl;;
}
