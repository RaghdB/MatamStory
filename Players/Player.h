#pragma once

#include <string>
//#include "Job.h"
class Job;
//#include "Character.h"
class Character;
#include <memory>
using std::string;

class Player {
public:
    int getMaxHP() const; // THIS NEEDS TO BE DELETED I THINK
    void STATS_TEST() const; // THIS NEEDS TO BE DELETED after testing.

    /**
     * Gets the description of the player
     *
     * @return - description of the player
    */
    string getDescription() const;

    /**
     * Gets the name of the player
     *
     * @return - name of the player
    */
    string getName() const;

    /**
     * Gets the current level of the player
     *
     * @return - level of the player
    */
    int getLevel() const;

    /**
     * Gets the of force the player has
     *
     * @return - force points of the player
    */
    int getForce() const;

    /**
     * Gets the amount of health points the player currently has
     *
     * @return - health points of the player
    */
    int getHealthPoints() const;


    /**
     * Gets the amount of coins the player has
     *
     * @return - coins of the player
    */
    int getCoins() const;

    int getCombatPower() const;

    void winTurn(unsigned loot);

    void levelUp();
    void loseTurn(unsigned damage);
    void loseHP(unsigned damage);

    void earn(unsigned loot);


    //----------------------------
    void setForce(int force);
    void setHP(int hp);
    void setCoins(int coins);
    void solarEclipse();
    void buyPotions();
    Player(string name, Job *job, Character *character);

private:
    int const defaultLevel = 1;
    int const defaultForce = 5;
    int const defaultMaxHP = 100;
    int const defaultCoins = 10;


    string name;
    unsigned int level;
    unsigned int force;
    unsigned int currentHP;
    unsigned int maxHP;
    unsigned int coins;

    // Job job;
    std::unique_ptr<Job> job; // Pointer to the current strategy
    std::unique_ptr<Character> character; // Pointer to the current strategy
    // Character character;
};
