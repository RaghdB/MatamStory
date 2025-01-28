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

    //returns combat power based on the job
    int getCombatPower() const;
    //wins a turn and earns loot, levels up, based on the job
    void winTurn(int loot);
    //adds 1 level to the player
    void levelUp();
    //loses turn -> loses hp
    void loseTurn(int damage);
    //takes out "damage" out of the current hp
    void loseHP(int damage);
    //adds "loot" amount to coins
    void earn(int loot);

    //---------setters--------------
    void setForce(int force);
    void setHP(int hp);
    void setCoins(int coins);
    //---------------------
    //applies solarEclipse on player based on his job
    int solarEclipse();
    //applies potionsMerchant on the player based on his character
    int buyPotions();
    //returns true if the player's current health is 0
    bool isKnocked() const;
    //---------------------------
    //operators to compare players (used for leaderboard implementation)
    friend bool operator<(const Player &p1, const Player &p2);
    friend bool operator>(const Player &p1, const Player &p2);
    //--------------------------

    //ctor.
    Player(const std::string &name,
        int maxHP,  int coins, std::unique_ptr<Job> job, std::unique_ptr<Character> character);

private:
    //consts to help with the class's function implementations
    int const DEFAULT_LEVEL = 1;
    int const DEFAULT_FORCE = 5;

    //fields of the class
    string name;
    int level;
    int force;
    int currentHP;
    int maxHP;
    int coins;

    //two fields to implement strategy design pattern
    std::unique_ptr<Job> job; 
    std::unique_ptr<Character> character; 
    
};
