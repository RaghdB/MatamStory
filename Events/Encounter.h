#pragma once

#include "Event.h"
#include <vector>
#include <memory>
class Encounter : public Event {
    //private consts for the class
    static const int NO_BUFF = 0;

protected:
    //class fields
    int combatPower;
    unsigned int loot;
    unsigned int damage;
    //general getDesc for Encounter, it is protected because subclasses call it
    virtual string getDescription() const override;
    

public:
    //a func that increases a monster's power based on the encounter
    virtual void buff();
    //ctor
    Encounter(int combatPower, int loot, int damage);
    //a func that takes a player and changes his stats based on the current event
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    //virtual dtor because Encounter inherits from an interface
    virtual ~Encounter(){};
    //returns the combat power
    int getCombatPower() const;
};


class Pack : public Encounter {

public:
    //ctor
    Pack(int combatPower, int loot, int damage);
    //reutrn details of the pack in the requested format
    virtual string getDescription() const override;
    //dtor
    ~Pack() = default;
    //a function that add a monster to the pack
    void addToPack(std::unique_ptr<Encounter> item);
    //a function that changes the player upon an encounter with a pack
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    //a function that updates the pack power based on how many balrogs it has
    void updatePackPower();

private:    
    //Pack class has a vector of  (encounters)
    std::vector<std::unique_ptr<Encounter>> pack;

};


class Snail : public Encounter {

public:
    //ctor
    Snail(int combatPower, int loot, int damage);
    //getDesc returns the details of a snail in the requested format
    virtual string getDescription() const override;
    //dtor
    ~Snail() = default;
};

class Slime : public Encounter {
public:
    //getDesc returns the details of a slime in the requested format
    virtual string getDescription() const override;
    ~Slime() = default;
    Slime(int combatPower, int loot, int damage);
};

class Balrog : public Encounter {
public:
    //ctor
    Balrog(int combatPower, int loot, int damage);
    //getDesc returns the details of a balrog in the requested format
    virtual string getDescription() const override;
    //a function that changes the player upon an encounter with a balrog
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    //dtor
    ~Balrog() = default;
    //SHOULD THIS BE PUBLIC?
    virtual void buff() override;

private:
    static const int BALROG_BUFF = 2;

};
