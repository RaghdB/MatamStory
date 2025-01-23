#pragma once

#include "Event.h"

class Encounter : public Event {
    //maybe no need for unsigned int check pdf
    unsigned int combatPower;
    unsigned int loot;
    unsigned int damage;

protected:
    virtual string getDescription() const override;
    void buff(int buff);
    virtual void applyEvent(std::shared_ptr<Player> player) override;

public:
    Encounter(int combatPower, int loot, int damage);

};


class Pack : public Encounter {

public:
    Pack(int combatPower, int loot, int damage, int members);
private:    
    int members;
    virtual string getDescription() const override;


};

class Snail : public Encounter {

public:
    Snail(int combatPower, int loot, int damage);
    virtual string getDescription() const override;
};

class Slime : public Encounter {
public:
    virtual string getDescription() const override;

    Slime(int combatPower, int loot, int damage);
};

class Balrog : public Encounter {
public:
    Balrog(int combatPower, int loot, int damage);
    virtual string getDescription() const override;
    virtual void applyEvent(std::shared_ptr<Player> player) override;

private:
    static const int BALROG_BUFF = 2;

};
