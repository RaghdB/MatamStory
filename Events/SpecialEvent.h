#pragma once

#include "Event.h"

class SpecialEvent : public Event{
public:
    virtual void applyEvent(std::shared_ptr<Player> player) = 0;
    virtual string getDescription() const  = 0;
    virtual ~SpecialEvent(){};
};

class SolarEclipse : public SpecialEvent{

    
public:
    SolarEclipse() = default;
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    virtual string getDescription() const override;
    ~SolarEclipse() = default;
};

class PotionsMerchant : public SpecialEvent{
    

public:
    PotionsMerchant() = default;
    virtual void applyEvent(std::shared_ptr<Player> player) override;
    virtual string getDescription() const override;
    ~PotionsMerchant() = default;
};