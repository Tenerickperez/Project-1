#include <iostream>
using namespace std;
#include "game.h"

int main() {
    Game gm; //  this sets up the cards and shuffles them
    gm.welcome();// displays the welcome message and asks for player names
    gm.start(); // starts the game
};

