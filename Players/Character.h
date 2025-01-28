#pragma once
#include <string>
#include "Player.h"
class Character {
public:
    //pure v-func, to be implemented in subclassses, returns type of character
    virtual std::string getCharacterName() const = 0;
    // pure v-func, to be implemented in subclassses, buys potions
    virtual int buyPotions(Player *player) const = 0;
    //virtual dtor with an empty implementation, because Character is an interface
    virtual ~Character(){};


protected:
    //consts that we need for the class' functions implemetaion
    static int const POTION_PRICE = 5;
    static int const POTION = 10;
};

class Responsible : public Character {
public:
    //returns the type of the character
    std::string getCharacterName() const override;
    //buys potions as if the character is responsible
    int buyPotions(Player *player) const override;
    //ctor
    Responsible() = default;
    //dtor
    ~Responsible() = default;
};

class RiskTaking : public Character {
public:
    // returns the type of the character
    std::string getCharacterName() const override;
    //ctor
    RiskTaking() = default;
    // dtor
    ~RiskTaking() = default;
    // buys potions as if the character is risk taking
    int buyPotions(Player *player) const override;
};
