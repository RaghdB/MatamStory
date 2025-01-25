#pragma once

#include "Event.h"
#include <vector>
#include <memory>
class Encounter : public Event {
    //maybe no need for unsigned int check pdf
    static const int NO_BUFF = 0;
    


protected:
    //unsigned and protected stuff
    int combatPower;
    unsigned int loot;
    unsigned int damage;
    virtual string getDescription() const override;
    

public:
    //should this be public?
    virtual void buff();
    Encounter(int combatPower, int loot, int damage);
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    virtual ~Encounter(){};
    int getCombatPower() const;
};


class Pack : public Encounter {

public:
    Pack(int combatPower, int loot, int damage);
    virtual string getDescription() const override;
    ~Pack() = default;
    void addToPack(std::unique_ptr<Encounter> item);
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    void updatePackPower();

private:    

    std::vector<std::unique_ptr<Encounter>> pack;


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
    //SHOULD THIS BE PUBLIC?
    virtual void buff() override;

private:
    static const int BALROG_BUFF = 2;

};
