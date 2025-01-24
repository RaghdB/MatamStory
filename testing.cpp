
#include <string>
#include <iostream>
#include <fstream>

#include "Events/Encounter.h"
#include "Players/Job.h"
#include "Players/Player.h"
#include "Players/Character.h"
#include "MatamStory.h"


using std::string;
using std::cout;
using std::endl;
using std::exception;
using std::ifstream;

int main() {
    PlayerFactory playerFactory1("Franics The Goat", "Warrior", "RiskTaking");
    std::shared_ptr<Player> p1 =  playerFactory1.create();
    cout << p1->getDescription() << endl;
    p1->STATS_TEST();

    PlayerFactory playerFactory2("Ostaz Sami OP", "Archer", "Responsible");
    std::shared_ptr<Player> p2 =  playerFactory2.create();
    cout << p2->getDescription() << endl;
    p2->STATS_TEST();

    PlayerFactory playerFactory3("Harry", "Magician", "Responsible");
    std::shared_ptr<Player> p3 =  playerFactory3.create();
    cout << p3->getDescription() << endl;
    p3->STATS_TEST();

    PlayerFactory playerFactory4("Harry", "Magician", "Responsible");
    std::shared_ptr<Player> p4 =  playerFactory4.create();
    cout << p4->getDescription() << endl;
    p4->STATS_TEST();
}

