#include "MatamStory.h"

#include "Utilities.h"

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


Character *PlayerFactory::getCharacter(const string &character) {
    if (character == "Responsible") {
        return new Responsible();
    } else if (character == "RiskTaking") {
        return new RiskTaking();
    }
    return nullptr;
}

Job *PlayerFactory::getJob(const string &jobType) {
    if (jobType == "Warrior") {
        return new Warrior();
    } else if (jobType == "Archer") {
        return new Archer();
    } else if (jobType == "Magician") {
        return new Magician();
    }
    return nullptr;
}

// Player PlayerFactory::create() {
//     Character *c1 = PlayerFactory::getCharacter(this->character);
//     Job *j1 = PlayerFactory::getJob(this->jobType);
//     return Player(this->playerName, j1, c1);
// }

Player PlayerFactory::create(const string& playerName, const string& jobType, const string& character) {
    Character *c1 = PlayerFactory::getCharacter(character);
    Job *j1 = PlayerFactory::getJob(jobType);
    return Player(playerName, j1, c1);
}
PlayerFactory::PlayerFactory(string name, string job, string character):  playerName(name), jobType(job), character(character) {
    create(name, jobType, character);
}
