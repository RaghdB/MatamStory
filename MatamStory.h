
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



    
    static std::map<int, std::shared_ptr<Player>> initLeaderBoard
        (const std::deque<std::shared_ptr<Player>> &playerQueue);

    static std::deque<std::unique_ptr<Event>> initEvents(std::istream &eventsStream);

    static std::deque<std::shared_ptr<Player>> initPlayers(std::istream &playersStream);

    //------------------------------------------
    //might not make them not static
    
    //static bool isValidPlayersFile(std::istream &playersStream);
    static bool isValidJob(const std::string &job);
    static bool isValidPlayerName(const std::string &name);
    static bool isValidCharacter(const std::string &character);
    static bool EnglishCharChecker(int c);

    static std::vector<std::string> extractToVector(std::istream &eventsStream);

    static bool isEventsVecValid(std::vector<string> eventsVec);
    static bool isNumberAfterPack(std::vector<string> eventsVec);
    static bool packSize(std::vector<string> eventsVec);
    static bool verifyPackSize(const std::vector<string> &eventsVec,
         std::vector<std::string>::iterator &it);

    static bool isDecimal(string word);

    //------------------------------------------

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
    string playerName;
    string jobType;
    string character;
    //test commit
    static std::unique_ptr<Character> getCharacter(const string &character);
    static std::unique_ptr<Job> getJob(const string &jobType);
    static const unsigned int ARCHER_COINS;
    static const unsigned int WARRIOR_HP;
    static const unsigned int DEFAULT_COINS;
    static const unsigned int DEFAULT_HP;

public:
    //const check
    PlayerFactory(const string &playerName, string jobType, string character);
    // Player create();
    std::shared_ptr<Player> create();


};


class EventFactory{

public:
    EventFactory(const string &eventName, vector<string> eventsVec,
         std::vector<string>::iterator &it);

    std::unique_ptr<Event> create();


private:

    string eventName;
    vector<string> eventsVec;
    static void extractPackInformation(vector<string> &eventsVec,
         std::vector<string>::iterator &it, vector<int> &result);

    static void initPackVector(unique_ptr<Pack> &pack,
         vector<string> &eventsVec, std::vector<string>::iterator &it);

    std::vector<string>::iterator &it;
    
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