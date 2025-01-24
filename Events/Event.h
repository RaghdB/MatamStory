
#pragma once

#include "../Players/Player.h"

class Event {
public:
    Event() = default;
    //--------------------------------
    virtual string getDescription() const = 0;
    virtual void applyEvent(std::shared_ptr<Player> player) = 0;
    virtual ~Event(){};
    //--------------------------------
    Event(const Event &other) = default;
    Event &operator=(const Event &ev) = default;
    
    
};
