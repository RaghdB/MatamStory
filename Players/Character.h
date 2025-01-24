#pragma once
#include <string>
#include "Player.h"

class Character {
public:
    virtual std::string getCharacterName() const = 0;
    virtual void buyPotions(Player *player) const = 0;
    virtual ~Character(){};


protected:
    static int const POTION_PRICE = 5;
    static int const POTION = 10;
};

class Responsible : public Character {
public:
    std::string getCharacterName() const override;
    void buyPotions(Player *player) const override;
    Responsible() = default;
};

class RiskTaking : public Character {
public:
    std::string getCharacterName() const override;
    RiskTaking() = default;
    void buyPotions(Player *player) const override;
};
