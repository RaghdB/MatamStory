
#pragma once

#include <iostream>

#include "Players/Player.h"
#include "Events/Event.h"
#include <memory>
#include <deque>
#include <map>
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
    void playTurn(Player &player);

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

    //----------------------------



    
    static std::map<int, std::shared_ptr<Player>> initLeaderBoard(const std::deque<std::shared_ptr<Player>> &playerQueue);
    

    static std::deque<std::shared_ptr<Player>> initPlayers(const string &playersFile);

    //------------------------------------------
    //might not make them static
    static bool isValidPlayersFile(const string &playersFile);
    static bool isValidJob(const std::string &job);
    static bool isValidPlayerName(const std::string &name);
    static bool isValidCharacter(const std::string &character);
    static bool EnglishCharChecker(int c);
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
    static const unsigned int ARCHER_COINS = 20;
    static const unsigned int WARRIOR_HP = 150;
    static const unsigned int DEFAULT_COINS = 10;
    static const unsigned int DEFAULT_HP = 100;

public:
    //const check
    PlayerFactory(const string &playerName, string jobType, string character);
    // Player create();
    std::shared_ptr<Player> create();


};