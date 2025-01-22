
#pragma once

#include "../Players/Player.h"

class Event {
public:
    /**
     * Gets the description of the event
     *
     * @return - the description of the event
    */
    virtual string getDescription() const = 0;
    virtual void applyEvent(std::shared_ptr<Player> player) const = 0;
    //might need to change to smart ptr
    

    virtual ~Event() {};
};
