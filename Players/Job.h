#pragma once
#include "Player.h"
#include <iostream>
#include <memory>
#include <string>

class Job {
public:
    virtual ~Job() = default;


    //maybe should get player object and use the getters
    virtual int getCombatPower(int force, int level) const;

    virtual void solarEclipse(Player* player) const = 0;

    virtual std::string getJobName() const;

    virtual void setInitValues(unsigned int &level, unsigned int &force, unsigned int &currentHP,
                               unsigned int &maxHP, unsigned int &coins) const;



protected:
    static const int SOLAR_FORCE_AMOUNT = 1;
    virtual void winRound(Player* player);
    virtual void winTurn(Player* player, int loot);
private:
};


class Archer : public Job {
public:
    void setInitValues(unsigned int &level, unsigned int &force, unsigned int &currentHP,
                       unsigned int &maxHP, unsigned int &coins) const override;

    std::string getJobName() const override;
    void solarEclipse(Player *player) const;



};

class Warrior : public Job {
public:
    const int hpLossPerTurn = 10;
    int getCombatPower(int force, int level) const override;

    void setInitValues(unsigned int &level, unsigned int &force, unsigned int &currentHP,
                       unsigned int &maxHP, unsigned int &coins) const override;

    std::string getJobName() const override;
    virtual void winTurn(Player* player, int loot) override;

    void solarEclipse(Player *player) const;
};

class Magician : public Job {
public:
    std::string getJobName() const override;
    void solarEclipse(Player *player) const;
};
