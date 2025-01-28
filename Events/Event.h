
#pragma once

#include "../Players/Player.h"

class Event {
public:
    //default ctor
    Event() = default;
    //--------------------------------
    //pure v-fun to be implemented in subclasses
    virtual string getDescription() const = 0;
    //pure v-func to be implemented in subclasses
    virtual void applyEvent(std::shared_ptr<Player> player) = 0;
    //virtual  destructor with empty implementation because Event is an interface
    virtual ~Event(){};
    //--------------------------------
    //ctor dtor
    Event(const Event &other) = default;
    Event &operator=(const Event &ev) = default;
    
    
};
