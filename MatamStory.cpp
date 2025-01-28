#include "MatamStory.h"
#include <fstream>
#include <vector>
#include "Utilities.h"
#include <algorithm>
#include "Players/Job.h"
#include "Players/Character.h"
#include "Players/Player.h"
#include <sstream>
#include <deque>
#include <stdexcept>
#include "Events/SpecialEvent.h"
#include "Events/Encounter.h"
#define DEAD 0
#define WIN 10

// <--------------- EVENT FACTORY DEFINED VALUES: --------------->
const int EventFactory::SNAIL_POWER = 5;
const int EventFactory::SNAIL_LOOT = 2;
const int EventFactory::SNAIL_DMG = 10;

const int EventFactory::SLIME_POWER = 12;
const int EventFactory::SLIME_LOOT = 5;
const int EventFactory::SLIME_DMG = 25;

const int EventFactory::BALROG_POWER = 15;
const int EventFactory::BALROG_LOOT = 100;
const int EventFactory::BALROG_DMG = 9001;
// <------------------------------------------------------------>

// <--------------- PLAYER FACTORY DEFINED VALUES: --------------->
const unsigned int PlayerFactory::ARCHER_COINS = 20;
const unsigned int PlayerFactory::WARRIOR_HP = 150;
const unsigned int PlayerFactory::DEFAULT_COINS = 10;
const unsigned int PlayerFactory::DEFAULT_HP = 100;
// <------------------------------------------------------------>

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

std::vector<std::string> MatamStory::extractToVector(std::istream &eventsStream)
{

    std::vector<std::string> result; 
    std::string str;

    while (eventsStream >> str)
    {

        result.push_back(str);
    }

    return result;
}

bool MatamStory::isEventsVecValid(std::vector<string> eventsVec){
    

    for (const std::string &word : eventsVec){

        if (word == "Snail" || word == "Slime" || word == "Balrog" || word == "Pack"
            || word == "SolarEclipse" || word == "PotionsMerchant"){
                continue;
        }

        //if we reach this part of the code it means that the word must be the number of items in a pack
        try{
            if(std::stoi(word) < 2){

                return false;

            }
        }catch(...){
            return false;
        }
        if(isDecimal(word)){
            return false;
        }
    }

    if (!isNumberAfterPack(eventsVec)){
        return false;
    }

    if(!packSize(eventsVec)){
        return false;
    }


    return true;
}

bool MatamStory::isNumberAfterPack(std::vector<string> eventsVec)
{
    for (auto it = eventsVec.begin(); it != eventsVec.end(); ++it){
        
        if(*it == "Pack"){
            it++;
            if (it == eventsVec.end()){
                return false;
            }else{
                try{
                    std::stoi(*it);
                }catch(...){
                    return false;
                }
                it--;
            }
        }

        try{
            stoi(*it);
            it--;
            if(it == eventsVec.end()){
                return false;
            }else{
                if(*it != "Pack"){
                    return false;
                }
                it++;
            }
        }catch(...){
            //not a number irreleant
            continue;
        }
    }

    return true;
}
// std::vector<std::string>::iterator &it
bool MatamStory::packSize(std::vector<string> eventsVec){


    for (auto it = eventsVec.begin(); it != eventsVec.end(); ++it){
        if(*it == "Pack"){

            if (!verifyPackSize(eventsVec, ++it)){
                return false;
            }
            it--;
        }
    }
    return true;
}

bool MatamStory::verifyPackSize(const std::vector<string> &eventsVec, std::vector<std::string>::iterator &it)
{
    if (it == eventsVec.end())
    {
        return false;
    }
    int packSize = std::stoi(*it);
    it++;
    while (packSize)
    {
        if (it == eventsVec.end())
        {
            return false;
        }

        if (*it == "SolarEclipse" || *it == "PotionsMerchant")
        {
            return false;
        }

        if (*it == "Pack")
        {
            std::vector<std::string>::iterator next_it = it;
            if (!verifyPackSize(eventsVec, ++next_it))
            {
                return false;
            }

            it = next_it;
            --packSize;
            continue;
        }

        ++it;
        --packSize;
    }

    return true;
}

bool MatamStory::isDecimal(string word)
{
    for (char c : word)
    {
        if (c == '.')
        {
            return true;
        }
    }
    return false;
}

MatamStory::MatamStory(std::istream &eventsStream, std::istream &playersStream) {
    /*===== TODO: Open and read events file =====*/

    /*==========================================*/
    
    this->events = initEvents(eventsStream);

    /*===== TODO: Open and Read players file =====*/

    this->players = initPlayers(playersStream);
    
    /*============================================*/
    this->leaderBoard = initLeaderBoard(this->players);

    this->m_turnIndex = 1;
}

void MatamStory::playTurn(shared_ptr<Player> player)
{
    /**
     * Steps to implement (there may be more, depending on your design):
     * 1. Get the next event from the events list
     * 2. Print the turn details with "printTurnDetails"
     * 3. Play the event
     * 4. Print the turn outcome with "printTurnOutcome"
    */
   //get raw ptr of the unique ptr
   //might need to make modifications here
   //Event *currEvent = (this->events[0].get());
   printTurnDetails(this->m_turnIndex, *player, *this->events[0]);
   this->events[0]->applyEvent(player);

   //might need to change this, look at mtm you
   events.push_back(std::move(events.front()));
   events.pop_front();

   m_turnIndex++;
}

void MatamStory::playRound() {
    printRoundStart();

    /*===== TODO: Play a turn for each player =====*/
    for (auto it = this->players.begin(); it != this->players.end(); ++it){
        if(! (*((*it).get())).isKnocked()){
            playTurn(*it);
        }
    }
    /*=============================================*/

    printRoundEnd();

    printLeaderBoardMessage();
    this->updateLeaderBoard();
    /*===== TODO: Print leaderboard entry for each player using "printLeaderBoardEntry" =====*/

    //might change later
    for (const auto &[rank, player] : this->leaderBoard){
        printLeaderBoardEntry(rank, *player);
    }

    /*=======================================================================================*/

    printBarrier();
}

// bool MatamStory::isGameOver() const {
//     /*===== TODO: Implement the game over condition =====*/
//     bool flag = true;

//     for (auto it = this->players.begin(); it != this->players.end(); ++it)
//     {
//         if((*it).get()->getHealthPoints() != DEAD){
//             flag = false;
//         }
//     }
//     if(flag){
//         return flag;
//     }

//     for (auto it = this->players.begin(); it != this->players.end(); ++it)
//     {
//         if ((*it).get()->getLevel() == WIN)
//         {
//             flag = true;
//         }
//     }

//     return flag;
//     /*===================================================*/
// }
bool MatamStory::isGameOver() const
{
    // Check if all players are dead
    bool allDead = true;
    for (const auto &player : players)
    {
        if (player->getHealthPoints() != DEAD)
        {
            allDead = false;
            break;
        }
    }
    if (allDead)
    {
        return true;
    }

    // Check if any alive player has reached level 10
    for (const auto &player : players)
    {
        if (player->getHealthPoints() != DEAD && player->getLevel() == WIN)
        {
            return true;
        }
    }

    return false;
}
void MatamStory::updateLeaderBoard(){

    std::vector<shared_ptr<Player>> tempVec(this->players.begin(), this->players.end());

    std::sort(tempVec.begin(), tempVec.end(), [](const std::shared_ptr<Player> p1, const std::shared_ptr<Player> p2)
              { return *p1 > *p2; });


    this->leaderBoard.clear(); 
    int index = 1;
    std::vector<std::shared_ptr<Player>>::iterator it;
    for (it = tempVec.begin(); it < tempVec.end(); it++)
    {
        this->leaderBoard[index++] = *it;
    }
}

/*
bool MatamStory::isValidPlayersFile(std::istream &playersStream)
{
    

    std::string line;
    while (std::getline(playersStream, line))
    {
        std::istringstream ss(line);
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
*/
void MatamStory::play() {
    printStartMessage();
    /*===== TODO: Print start message entry for each player using "printStartPlayerEntry" =====*/
    int index = 1;
    for (auto it = this->players.begin(); it != this->players.end(); ++it){
        printStartPlayerEntry(index, *((*it).get()));
        index++;
    }

    /*=========================================================================================*/
    printBarrier();
    
    while (!isGameOver()) {
        playRound();
    }
    

    printGameOver();
    /*===== TODO: Print either a "winner" message or "no winner" message =====*/
    if (check_winner()){
        printWinner(*this->leaderBoard[1]);
    }
    else{
        printNoWinners();
    }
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

std::deque<std::unique_ptr<Event>> MatamStory::initEvents(std::istream &eventsStream){

    std::vector<std::string> eventsVec = extractToVector(eventsStream);
    if (!isEventsVecValid(eventsVec)){
        throw std::runtime_error("Invalid Events File");
    }

    std::deque<std::unique_ptr<Event>> resultDeque;

    for (std::vector<string>::iterator it = eventsVec.begin(); it != eventsVec.end(); ++it){
        //must skip the pack.
        EventFactory eventFactory(*it, eventsVec,it);
        unique_ptr<Event> ev = eventFactory.create();
        resultDeque.push_back(std::move(ev));
    }
    if(resultDeque.size() < 2){
        throw std::runtime_error("Invalid Events File");
    }

    return resultDeque;
}
/*
std::deque<std::shared_ptr<Player>> MatamStory::initPlayers(std::istream &playersStream)
{
    std::deque<std::shared_ptr<Player>> resultQ; 
    bool flag = MatamStory::isValidPlayersFile(playersStream);
    if (flag == false)
    {
        
        throw std::runtime_error("Invalid Players File");
    }

    

    std::string line;
    while (std::getline(playersStream, line)){
        
        std::istringstream iss(line);
        std::string playerName, job, character;
        iss >> playerName >> job >> character;
        
        PlayerFactory playerFactory(playerName, job, character);
        std::shared_ptr<Player> p1 =  playerFactory.create();
        
        resultQ.push_back(std::move(p1));
    }

    if (resultQ.size() >= 2 && resultQ.size() <= 6){
        return resultQ;
    }else{
        
        throw std::runtime_error("Invalid Players File (wrong size)");
    }
    
}*/
//double check this
std::deque<std::shared_ptr<Player>> MatamStory::initPlayers(std::istream &playersStream){

    std::deque<std::shared_ptr<Player>> resultQ;
    std::string line;

    while (std::getline(playersStream, line)){
        std::istringstream iss(line);
        std::string playerName, job, character;
        if (!(iss >> playerName >> job >> character)){
            throw std::runtime_error("Invalid Players File");
        }
        std::string test;
        if (iss >> test){
            throw std::runtime_error("Invalid Players File");
        }
        if (!isValidPlayerName(playerName) || !isValidJob(job) || !isValidCharacter(character)){
            throw std::runtime_error("Invalid Players File");
        }


        PlayerFactory playerFactory(playerName, job, character);
        std::shared_ptr<Player> p1 = playerFactory.create();
        resultQ.push_back(std::move(p1));


    }
    if (resultQ.size() < 2 || resultQ.size() > 6){
        throw std::runtime_error("Invalid Players File");
    }

    return resultQ;
}

EventFactory::EventFactory(const string &eventName, vector<string> eventsVec, std::vector<string>::iterator &it) :
     eventName(eventName), eventsVec(eventsVec), it(it)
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
        return make_unique<Balrog>(BALROG_POWER, BALROG_LOOT, BALROG_DMG);
    }

    if(this->eventName == "Pack"){
        //my goal is to create a pack object that has a vector of everyone

        std::vector<int> packInformation(3);
        //maybe here no need to copy the iterator
        std::vector<string>::iterator copyOfIt(this->it);

        
        //create temp pack with all the correct information
        extractPackInformation(this->eventsVec, copyOfIt, packInformation);
        unique_ptr<Pack> temp = make_unique<Pack>(packInformation[0], packInformation[1], packInformation[2]);
        initPackVector(temp, this->eventsVec, this->it);
        this->it--;
        return std::move(temp);
    }

    return nullptr;
}

void EventFactory::extractPackInformation(vector<string> &eventsVec, 
    std::vector<string>::iterator &it, vector<int> &result){

    it++;
    int members = std::stoi(*it);
    it++;
    while (members != 0){
        if (*it == "Snail"){
            result[0] += SNAIL_POWER;
            result[1] += SNAIL_LOOT;
            result[2] += SNAIL_DMG;
        }
        if (*it == "Slime"){
            result[0] += SLIME_POWER;
            result[1] += SLIME_LOOT;
            result[2] += SLIME_DMG;
        }
        if (*it == "Balrog"){
            result[0] += BALROG_POWER;
            result[1] += BALROG_LOOT;
            result[2] += BALROG_DMG;
        }

        if (*it == "Pack"){
            extractPackInformation(eventsVec, it, result);
            members--;
            continue;
        }
        it++;
        members--;
    }
}

void EventFactory::initPackVector(unique_ptr<Pack> &pack, vector<string> &eventsVec, std::vector<string>::iterator &it){
    it++;
    int members = std::stoi(*it);
    it++;
    while (members != 0)
    {
        if (*it == "Snail"){
            unique_ptr<Snail> snail = make_unique<Snail>(SNAIL_POWER, SNAIL_LOOT, SNAIL_DMG);
            pack->addToPack(std::move(snail));
        }
        if (*it == "Slime"){
            unique_ptr<Slime> slime = make_unique<Slime>(SLIME_POWER, SLIME_LOOT, SLIME_DMG);
            pack->addToPack(std::move(slime));
        }
        if (*it == "Balrog"){
            unique_ptr<Balrog> balrog = make_unique<Balrog>(BALROG_POWER, BALROG_LOOT, BALROG_DMG);
            pack->addToPack(std::move(balrog));
        }

        if (*it == "Pack"){
            initPackVector(pack, eventsVec, it);
            members--;
            continue;
        }
        it++;
        members--;
    }
}

bool MatamStory::check_winner() const{
    bool flag = false;

    for (auto it = this->players.begin(); it != this->players.end(); ++it)
    {
        if ((*it).get()->getLevel() == WIN){
            flag = true;
        }
        
    }

    return flag;
}