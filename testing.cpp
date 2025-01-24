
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

    Player p1("Frank",new Warrior(), new RiskTaking());
    PlayerFactory factory("Sinatra", "Magician", "Responsible");
    Player p2 = factory.create();
    // Player p2 = PlayerFactory::create("Sinatra", "Magician", "Responsible");

    // Player p3("Halloun  ",new Archer(), new RiskTaking());
    // Slime raghd(100,2,6);
    // cout << raghd.getDescription() << endl;


    p1.STATS_TEST();
    p2.STATS_TEST();
    // p3.STATS_TEST();
    cout << "Hello World!" << endl;

}

