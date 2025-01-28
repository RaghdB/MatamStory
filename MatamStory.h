
#pragma once

#include <iostream>

#include "Players/Player.h"
#include "Events/Encounter.h"
#include "Events/Event.h"
#include <memory>
#include <deque>
#include <map>
#include <vector>
using namespace std;
class MatamStory{
private:
    unsigned int m_turnIndex;
    deque<shared_ptr<Player>> players;
    deque<unique_ptr<Event>> events;
    map<int, shared_ptr<Player>> leaderBoard;

    /**
     * Playes a single turn for a player
     *
     * @param player - the player to play the turn for
     *
     * @return - void
     */
    void playTurn(shared_ptr<Player> player);

    /**
     * Plays a single round of the game
     *
     * @return - void
    */
    void playRound();

    /**
     * Checks if the game is over
     *
     * @return - true if the game is over, false otherwise
    */
    bool isGameOver() const;
    //----------------------------
    void updateLeaderBoard();
    bool check_winner() const;
    
    //----------------------------



    //a static helper function that initalises the leaderboard map
    static std::map<int, std::shared_ptr<Player>> initLeaderBoard
        (const std::deque<std::shared_ptr<Player>> &playerQueue);
    // a static helper function that initalises the events deque
    static std::deque<std::unique_ptr<Event>> initEvents(std::istream &eventsStream);
    // a static helper function that initalises the players deque
    static std::deque<std::shared_ptr<Player>> initPlayers(std::istream &playersStream);

    //-----------------helper functions---------------------
    //validates job name string
    static bool isValidJob(const std::string &job);
    //validates player name string
    static bool isValidPlayerName(const std::string &name);
    //validates character name string
    static bool isValidCharacter(const std::string &character);
    //returns true if the ascii number represents a character in english
    static bool EnglishCharChecker(int c);
    //takes an openeed file and extracts its information to a vector of strings
    static std::vector<std::string> extractToVector(std::istream &eventsStream);
    //validates the event input files after extracting it to a vector
    static bool isEventsVecValid(std::vector<string> eventsVec);
    //validates the after the word "Pack" there is a number
    //also that  before a number the word "Pack" exists
    static bool isNumberAfterPack(std::vector<string> eventsVec);
    //returns true, if there are exactly enouch monsters in the pack
    static bool packSize(std::vector<string> eventsVec);
    static bool verifyPackSize(const std::vector<string> &eventsVec,
         std::vector<std::string>::iterator &it);
    //returns true if the string is a decimal number     
    static bool isDecimal(string word);

    //---------------------------------------------------------

public:
    /**
     * Constructor of MatamStory class
     *
     * @param eventsStream - events input stream (file)
     * @param playersStream - players input stream (file)
     *
     * @return - MatamStory object with the given events and players
     *
    */
    MatamStory(std::istream& eventsStream, std::istream& playersStream);

    /**
     * Plays the entire game
     *
     * @return - void
    */
    void play();
};

class PlayerFactory{
    //factory fields
    string playerName;
    string jobType;
    string character;
    
    //helper function, that returns character object based on the string from the input
    static std::unique_ptr<Character> getCharacter(const string &character);
    // helper function, that returns job object based on the string from the input
    static std::unique_ptr<Job> getJob(const string &jobType);

    //const that we need to use in the implementations of the functions of the class
    static const unsigned int ARCHER_COINS;
    static const unsigned int WARRIOR_HP;
    static const unsigned int DEFAULT_COINS;
    static const unsigned int DEFAULT_HP;

public:
    //ctor
    PlayerFactory(const string &playerName, string jobType, string character);
    // factory create function, returns the correct player with the correct initia values
    std::shared_ptr<Player> create();


};


class EventFactory{

public:
    //ctor
    EventFactory(const string &eventName, vector<string> eventsVec,
         std::vector<string>::iterator &it);
    
    // factory create function, returns the correct player with the correct initia values
    std::unique_ptr<Event> create();


private:
    //fields of the factory
    string eventName;
    vector<string> eventsVec;
    std::vector<string>::iterator &it;

    /*a helper function that extract inital power, loot, dmg for encounters
        and saves them in a vector of integers of size 3
    */
    static void extractPackInformation(vector<string> &eventsVec,
         std::vector<string>::iterator &it, vector<int> &result);

    /*a helper function that takes a pack, vector of events, and an iterator
        to the current pack.
            the function adds all the monsters to the pack*/     
    static void initPackVector(unique_ptr<Pack> &pack,
         vector<string> &eventsVec, std::vector<string>::iterator &it);

    
    //consts that we need to use in the implementation of the functions
    //--------------------------
    static const int SNAIL_POWER;
    static const int SNAIL_LOOT;
    static const int SNAIL_DMG;
    //--------------------------
    static const int SLIME_POWER;
    static const int SLIME_LOOT;
    static const int SLIME_DMG;
    //-----------------------------
    static const int BALROG_POWER;
    static const int BALROG_LOOT;
    static const int BALROG_DMG;
};