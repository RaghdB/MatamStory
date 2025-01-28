#pragma once

#include "Event.h"

class SpecialEvent : public Event{
public:
    //pure v-func to be implemented in subclasses, the func applies
    //the current event to the given player
    virtual void applyEvent(std::shared_ptr<Player> player) = 0;
    // pure v-func to be implemented in subclasses, the func returns
    // the details of an event
    virtual string getDescription() const  = 0;
    //virtual dtor with empty implementation because the class is an interface
    virtual ~SpecialEvent(){};
};

class SolarEclipse : public SpecialEvent{

    
public:
    //ctor
    SolarEclipse() = default;
    //applies solarEclipse event on the given player
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    //returns the details of a solarEclipse event
    virtual string getDescription() const override;
    //dtor
    ~SolarEclipse() = default;
};

class PotionsMerchant : public SpecialEvent{
    
public://ctor
    PotionsMerchant() = default;
    //applies PotionsMerchant event on the given player
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    //retuns the details of a PotionsMerchant event
    virtual string getDescription() const override;
    //dtor
    ~PotionsMerchant() = default;
};