#pragma once

#include "Event.h"

class SpecialEvent : public Event{
    virtual void applyEvent(std::shared_ptr<Player> player) const = 0;
    virtual string getDescription() const  = 0;
};

class SolarEclipse : public SpecialEvent{

    virtual void applyEvent(std::shared_ptr<Player> player) const override;
    virtual string getDescription() const override;

public:
    SolarEclipse() = default;
    

};

class PotionsMerchant : public SpecialEvent{
    virtual void applyEvent(std::shared_ptr<Player> player) const override;
    virtual string getDescription() const override;

public:
    PotionsMerchant() = default;
};