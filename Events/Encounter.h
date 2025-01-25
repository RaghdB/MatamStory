#pragma once

#include "Event.h"
#include <vector>
#include <memory>
class Encounter : public Event {
    //maybe no need for unsigned int check pdf
    int combatPower;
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
    void addToPack(unique_ptr<Encounter> item);
    virtual void applyEvent(std::shared_ptr<Player> player) override;

private:    
    int members;
    std::vector<unique_ptr<Encounter>> pack;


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
