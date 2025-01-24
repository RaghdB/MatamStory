#pragma once

#include "Event.h"

class Encounter : public Event {
    //maybe no need for unsigned int check pdf
    unsigned int combatPower;
    unsigned int loot;
    unsigned int damage;


protected:
    virtual string getDescription() const override;
    virtual void buff(int buff);

public:
    
    Encounter(int combatPower, int loot, int damage);
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    virtual ~Encounter(){};
};


class Pack : public Encounter {

public:
    Pack(int combatPower, int loot, int damage, int members);
    virtual string getDescription() const override;
    ~Pack() = default;
private:    
    int members;
    


};

class Snail : public Encounter {

public:
    Snail(int combatPower, int loot, int damage);
    virtual string getDescription() const override;
    ~Snail() = default;
};

class Slime : public Encounter {
public:
    virtual string getDescription() const override;
    ~Slime() = default;
    Slime(int combatPower, int loot, int damage);
};

class Balrog : public Encounter {
public:
    Balrog(int combatPower, int loot, int damage);
    virtual string getDescription() const override;
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    ~Balrog() = default;

private:
    static const int BALROG_BUFF = 2;

};
