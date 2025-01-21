#pragma once

#include "Event.h"

class SpecialEvent : public Event{
    virtual string getDescription() const  = 0;
};

class SolarEclipse : public SpecialEvent{

    virtual string getDescription() const override;
};

class PotionsMerchant : public SpecialEvent{

    virtual string getDescription() const override;
};