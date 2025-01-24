
#pragma once

#include "../Players/Player.h"

class Event {
public:
    Event() = default;
    //--------------------------------
    virtual string getDescription() const;
    virtual void applyEvent(std::shared_ptr<Player> player);
    virtual ~Event(){};
    //--------------------------------
    Event(const Event &other) = default;
    Event &operator=(const Event &) = default;

    
};
