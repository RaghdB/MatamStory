#include "Player.h"
#include "Job.h"
#include "Character.h"

Player::Player(const std::string &name,
               unsigned int maxHP, unsigned int coins, std::unique_ptr<Job> job, std::unique_ptr<Character> character)
    : name(name), currentHP(maxHP), maxHP(maxHP), coins(coins), job(std::move(job)), character(std::move(character))
{

    this->level = Player::DEFAULT_LEVEL;
    this->force = Player::DEFAULT_FORCE;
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
// int Player::Add2HealthPoints(int HP) {
//     this->currentHP += HP;
// }
int Player::getMaxHP() const // THIS NEEDS TO BE DELETED I THINK
{
    // THIS NEEDS TO BE DELETED I THINK
    // THIS NEEDS TO BE DELETED I THINK
    return maxHP; // THIS NEEDS TO BE DELETED I THINK
} // THIS NEEDS TO BE DELETED I THINK

int Player::getCoins() const {
    return coins;
}

void Player::setForce(int force){
    this->force = force;
}

void Player::setHP(int hp){
    this->currentHP = hp;
}

void Player::setCoins(int coins){
    this->coins = coins;
}

int Player::solarEclipse()
{
    return this->job->solarEclipse(this);
}

/**
 * Gets the description of the player
 *
 * @return - description of the player
 */
int Player::buyPotions(){

    return this->character->buyPotions(this);

}
bool Player::isKnocked() const
{
    return this->getHealthPoints() == 0;
}
string Player::getDescription() const
{
    return name + ", " + this->job->getJobName() + " with " + this->character->getCharacterName() +
           " character (level " + std::to_string(level) + ", force " + std::to_string(force) + ")";
}

int Player::getCombatPower() const {
    return this->job->getCombatPower(this->getForce(), this->getLevel());
}

void Player::winTurn(unsigned loot)
{
    this->job->winTurn(this, loot);
    // print function here maybe?
}



void Player::levelUp() {
    this->level++;
}

void Player::loseTurn(unsigned damage) {
    loseHP(damage);
}

void Player::loseHP(unsigned damage) {
    this->currentHP -= damage;

    if (this->currentHP < 0) {
        this->currentHP = 0;
    }
}

void Player::earn(unsigned loot) {
    this->coins += loot;
}

void Player::STATS_TEST() const {
    std::cout << "NAME: " << this->getName() << ", Level: " << this->getLevel() << ", Force: " <<
            this->getForce() << ", HP: " << this->getHealthPoints() << ", MAX HP: " << this->
            getMaxHP() << ", Coins: " << this->getCoins() << ", job: " << this->job->getJobName() <<
            ", Character: " << this->character->getCharacterName() << std::endl;;
}

bool operator<(const Player &p1, const Player &p2)
{
    if (p1.getLevel() != p2.getLevel())
        return p1.getLevel() < p2.getLevel();
    if (p1.getCoins() != p2.getCoins())
        return p1.getCoins() < p2.getCoins();
    return p1.getName() > p2.getName();
}

bool operator>(const Player &p1, const Player &p2)
{
    if (p1.getLevel() != p2.getLevel())
        return p1.getLevel() > p2.getLevel();
    if (p1.getCoins() != p2.getCoins())
        return p1.getCoins() > p2.getCoins();
    return p1.getName() < p2.getName();
}