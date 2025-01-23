#include "MatamStory.h"
#include <fstream>
#include <vector>
#include "Utilities.h"
#include <algorithm>
#include "Players/Job.h"
#include "Players/Character.h"
#include <sstream>
#include <deque>
#include <stdexcept>
#include "SpecialEvent.h"
#include "Encounter.h"

 bool MatamStory::isValidCharacter(const std::string &character)
 {
     return (character == "Responsible" || character == "RiskTaking");
}
bool MatamStory::isValidJob(const std::string &job)
{
    return (job == "Magician" || job == "Warrior" || job == "Archer");
}
bool MatamStory::isValidPlayerName(const std::string &name)
{
    if (name.size() < 3 || name.size() > 15)
        return false;

    for (char ch : name)
    {
        if (!EnglishCharChecker(ch))
            return false;
    }

    return true;
}

bool MatamStory::EnglishCharChecker(int c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

MatamStory::MatamStory(std::istream &eventsStream, std::istream &playersStream) {
    /*===== TODO: Open and read events file =====*/

    /*==========================================*/


    /*===== TODO: Open and Read players file =====*/

    /*============================================*/


    this->m_turnIndex = 1;
}

void MatamStory::playTurn(Player &player) {
    /**
     * Steps to implement (there may be more, depending on your design):
     * 1. Get the next event from the events list
     * 2. Print the turn details with "printTurnDetails"
     * 3. Play the event
     * 4. Print the turn outcome with "printTurnOutcome"
    */

    m_turnIndex++;
}

void MatamStory::playRound() {
    printRoundStart();

    /*===== TODO: Play a turn for each player =====*/

    /*=============================================*/

    printRoundEnd();

    printLeaderBoardMessage();

    /*===== TODO: Print leaderboard entry for each player using "printLeaderBoardEntry" =====*/

    /*=======================================================================================*/

    printBarrier();
}

bool MatamStory::isGameOver() const {
    /*===== TODO: Implement the game over condition =====*/
    return false; // Replace this line
    /*===================================================*/
}

bool MatamStory::isValidPlayersFile(const std::string &playersFile)
{
    std::ifstream file(playersFile);
    if (!file.is_open())
    {
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string playerName, role, behavior;

        if (!(ss >> playerName >> role >> behavior))
        {
            return false;
        }

        std::string testStr;
        if (ss >> testStr)
        {
            return false;
        }

        if (!isValidPlayerName(playerName))
        {
            return false;
        }

        if (!isValidJob(role))
        {
            return false;
        }

        if (!isValidCharacter(behavior))
        {
            return false;
        }
    }

    return true;
}

void MatamStory::play() {
    printStartMessage();
    /*===== TODO: Print start message entry for each player using "printStartPlayerEntry" =====*/

    /*=========================================================================================*/
    printBarrier();

    while (!isGameOver()) {
        playRound();
    }

    printGameOver();
    /*===== TODO: Print either a "winner" message or "no winner" message =====*/

    /*========================================================================*/
}

std::unique_ptr<Character> PlayerFactory::getCharacter(const std::string &character)
{
    if (character == "Responsible")
    {
        return std::make_unique<Responsible>(); 
    }
    else if (character == "RiskTaking")
    {
        return std::make_unique<RiskTaking>(); 
    }
    return nullptr; 
}

std::unique_ptr<Job> PlayerFactory::getJob(const string &jobType) {
    if (jobType == "Warrior") {
        return std::make_unique<Warrior>();
    } else if (jobType == "Archer") {
        return std::make_unique<Archer>();
    } else if (jobType == "Magician") {
        return std::make_unique<Magician>();
    }
    return nullptr;
}

std::shared_ptr<Player> PlayerFactory::create(){

    std::unique_ptr<Character>  c1 = PlayerFactory::getCharacter(this->character);
    std::unique_ptr<Job>  j1 = PlayerFactory::getJob(this->jobType);

    if(this->jobType == "Archer"){

        return std::make_shared<Player>(this->playerName, DEFAULT_HP, ARCHER_COINS, std::move(j1), std::move(c1));
    }

    if (this->jobType == "Warrior")
    {

        return std::make_shared<Player>(this->playerName, WARRIOR_HP, DEFAULT_COINS, std::move(j1), std::move(c1));
    }

    return std::make_shared<Player>(this->playerName, DEFAULT_HP, DEFAULT_COINS, std::move(j1), std::move(c1));
}





PlayerFactory::PlayerFactory(const string &name, string job, string character): 
    playerName(name), jobType(job), character(character) {
}

std::map<int, std::shared_ptr<Player>> MatamStory::initLeaderBoard(const std::deque<std::shared_ptr<Player>> &playerDeque)
{
    std::map<int, std::shared_ptr<Player>> leaderBoard;
    std::vector<std::shared_ptr<Player>> tempVec(playerDeque.begin(), playerDeque.end());
    // algorithm
    std::sort(tempVec.begin(), tempVec.end(), [](const std::shared_ptr<Player> &p1, const std::shared_ptr<Player> &p2)
              { return p2->getName() < p1->getName(); });

    std::sort(tempVec.begin(), tempVec.end(), [](const std::shared_ptr<Player> &p1, const std::shared_ptr<Player> &p2)
          { return p2->getCoins() < p1->getCoins(); });

    int index = 1;

    for (typename std::vector<std::shared_ptr<Player>>::iterator it = tempVec.begin(); it < tempVec.end(); it++)
    {
        leaderBoard[index++] = *it;
    }
    // players.erase(players.begin(), players.end());

    return leaderBoard;
}

std::deque<std::shared_ptr<Player>> MatamStory::initPlayers(const string &playersFile)
{
    std::deque<std::shared_ptr<Player>> resultQ;
    bool flag = MatamStory::isValidPlayersFile(playersFile);
    if (flag == false)
    {
        throw std::runtime_error("Players file is invalid: " + playersFile);
    }
    std::ifstream file(playersFile);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open file: " + playersFile);
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream iss(line);
        std::string playerName, job, character;
        iss >> playerName >> job >> character;

        PlayerFactory playerFactory(playerName, job, character);
        std::shared_ptr<Player> p1 =  playerFactory.create();
        
        resultQ.push_back(std::move(p1));
    }

    return resultQ;
}

EventFactory::EventFactory(const string &eventName) : eventName(eventName)
{
}

std::unique_ptr<Event> EventFactory::create(){

    if (this->eventName == "PotionsMerchant") {
        return make_unique<PotionsMerchant>();
    }

    if (this->eventName == "SolarEclipse"){
        return make_unique<SolarEclipse>();
    }

    if (this->eventName == "Snail"){
        return make_unique<Snail>(SNAIL_POWER,SNAIL_LOOT,SNAIL_DMG);
    }

    if (this->eventName == "Slime"){
        return make_unique<Slime>(SLIME_POWER,SLIME_LOOT,SLIME_DMG);
    }
    
    if (this->eventName == "Balrog"){
        return make_unique<Slime>(BALROG_POWER, BALROG_LOOT, BALROG_DMG);
    }

    return nullptr;
}
