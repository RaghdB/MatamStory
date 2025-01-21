#pragma once

#include "Event.h"

class Encounter : public Event {
    //maybe no need for unsigned int check pdf
    unsigned int combatPower;
    unsigned int loot;
    unsigned int damage;
protected:    
    virtual string getDescription() const override;
    virtual void applyEvent(std::shared_ptr<Player> player) const;
};


class Pack : public Encounter{
    int members;
    virtual string getDescription() const override;
};

class Snail : public Encounter{

    virtual string getDescription() const override;
};

class Slime : public Encounter{

    virtual string getDescription() const override;
};

class Balrog : public Encounter{

    virtual string getDescription() const override;
};
