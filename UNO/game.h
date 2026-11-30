#ifndef GAME_H
#define GAME_H

#include <list>
#include <set>
#include <iostream>
using namespace std;
#include "player.h"
#include "deck.h"

class Game {
    public : 

        void welcome(); // start message and asks for player options
        Game() {
            // this draws 7 cards for both players
            for (int i = 0; i < 7; i++) {
                drawcard(0);
                drawcard(1);
            }
            // this just sets up the color and deck
            // it also flips the first card of the pile
            Card c = deck.flip();
            currentcolor = c.getcolor();
            // this is used to determine the turns
            turnorder.push(0);
            turnorder.push(1);
        }
        bool drawcard(int p); // draws one card for the player
        int start(); // main game loop
        int turn(); // handles the player's turn
        void turninfo(string name); // prints who's turn it is 
        bool checkcard(const Card &); // checks if the card can be played
        void playcard(int, int index); // plays the choosen cards
        void showpile(); // prints the to card in the pile
        void showhand(player & ); // shows your deck
        void results(int); // prints the stats at the end of the game
        int check_input(); // validates input
        void bot_turn(int c); // this handles a bot's turn

    private:

        bool bot = false; // used to check if game is 2 players or 1 player
        bool skipped = false; // checks if the card is skip
        player players[2]; // two players
        Deck deck; 
        int actionvalue = 10; // 10 is skip
        int currentcolor; // the color in the pile
        queue<int> turnorder; // turns
        list<string> response = {"y", "Y"}; // used to validate input
        multiset<int> playedcards; // every card played
        multimap<int, string> allcardsplayed; // player num and card played
        bool turndone = false;
        bool inputvalid = false;

};

void Game::bot_turn(int c) {
    player &p = players[c];  // this just makes a copy of the data
    showpile(); // shows the top card needed
    cout << endl;

    cout << "Bot is thinking....." << endl;
    showhand(p); // shows deck

    int pick = -1;
    bool founds =  false; // this is foundskip
    for (int i = 0; i < p.count() && founds == false; i++) {
        Card card = p.getcard(i); //gets card i and saves it
        if (checkcard(card)) { // gets if card i can be played
            if (card.isskip()) { // checks for skip
                pick = i;
                founds = true;
            }
            else if (pick == -1) {
                // saves the playable card
                pick = i; 
            }
        }
    }

    // this plays the card
    if (pick != -1) {
        playcard(c, pick);
        cout << "Bot now has " << p.count() << " cards" << endl;
        return ; // exits
    }

    // this draws a card
    cout << "Bot has no playable cards, he will have to draw a card" << endl;
    if (drawcard(c) == false) {
        cout << "No Cards Left To Draw" << endl;
        return; // exits
    }
    int last = p.count() -1;
    cout << "Bot Drew " << p.getcard(last).name() << endl;
    if (checkcard(p.getcard(last))) { // checks if card can be played
        cout << "Bot can play the drawn card" << endl;
        playcard(c,last); 
    } else {
        cout << "Bot can't play its card, he loses his turn" << endl;
    }
    cout << "Bot now has " << p.count() << " cards" << endl; 

}

void Game::showhand(player &p) {

    // this just shows the deck and displays it using 1. 2. 3. etc...
    cout << "This Is " << p.getname() << "'s deck" << endl;
    list<Card>& hand = p.gethand();
    int n = 1;
    for (list<Card>::const_iterator it = hand.begin(); it != hand.end(); ++it) {
        cout << "  " << n << ". " << it->name() ;
        n++;
    }
    cout << endl;

}
void Game::showpile() {
    // shows what card you need
    Card t = deck.top();
    cout << "Top Card To Match: " << t.name() << endl;

}
void Game::playcard(int p, int index) {
    Card c = players[p].removecard(index); // removes the card index num
    deck.removediscard(c); // removews it from discard
    playedcards.insert(c.getnum()); // adds it to history
    allcardsplayed.insert({p, c.name()}); // adds to history
    
    cout << players[p].getname() << " has played " << c.name() << endl;
    currentcolor = c.getcolor();

    skipped = c.isskip();

    //checks for skip
    if (skipped == true) {
        cout << "Skipped! " << players[1 - p].getname() << " loses a turn" << endl;
        int skipped = turnorder.front();
        turnorder.pop();
        turnorder.push(skipped);
    }

}
bool Game::checkcard(const Card &c) {
    // checks if card is valid
    Card t = deck.top();
    if (c.getcolor() == currentcolor || c.getnum() == t.getnum()) {
        return true;
    };
    return false;
}

void Game::turninfo(string name) {
    // turn info for the player
    string r;
    cout << endl;
    cout << "It is now's " << name << " turn" << endl;
}

int Game::check_input() {
    // just validates input
    int input;
    inputvalid = false;

    while (inputvalid == false ) {
        cin >> input;
        if (cin.fail() || input < 1 && input > 10) {
            cin.clear();
            cin.ignore(10000,'\n');
            cout << "Input Invalid, Try Again!" << endl;
        } else {
            cin.ignore(10000, '\n');
            inputvalid = true;
        }
    }
    return input;
}

int Game::turn() {
    string r; // for input
    int c = turnorder.front(); // saves turn num
    turnorder.pop(); // moves turn order to the other player
    turnorder.push(c); // moves turn order
    player& p = players[c]; // saves a copy of the data

    turninfo(p.getname()); // shows who's turn it is
    turndone = false;

    // checks if the game is vs a bot
    if (bot == true && c == 1) {
        bot_turn(c);
        turndone = true;
    }

    while (turndone == false) {
        showpile(); // shows the top card in the pile
        showhand(p); // shows deck
        cout << "Play a card number or draw. To draw a new card type (100)" << endl;
        int input = check_input(); // checks input

        if (input == 100) { // 100 = draw
            bool drew = drawcard(c); // checks if drew was sucessful
            if (drew == false) {
                cout << "No Cards Left To Draw" << endl;
                turndone = true; // exits
            } else {
                int last = p.count() -1;
                cout << "You Drew " << p.getcard(last).name() << endl;
                cout << "Play It? (Y/N)" << endl;
                getline(cin, r);
                if (find(response.begin(), response.end(), r)!= response.end()) {
                    if(checkcard(p.getcard(last))) {
                        playcard(c, last);
                    } else {
                    cout << "You can't play that, you have lost your turn" << endl;
                    }
                }
                turndone = true; //exits
            }
        }  
        // checks if user put a number larger than their deck size
        else if (input < 1 || input > p.count()) {
            cout << "Invalid Choice" << endl;
            cout << "Try again" << endl;
        } else {
            if(checkcard(p.getcard(input - 1)) == true) { // cheeks if you can play that card
                playcard(c, input - 1);
                turndone = true;
            } else {
                cout << "You can't play that card" << endl;
            }
        }
    }
    
    if (p.count() == 1) {
        cout << p.getname() << "has uno!" << endl;
    } 

    int winner = 100;
    if (p.count() == 0) {
        winner = c;
    }
    return winner;
}
int Game::start() {
    // checks if there's a winner or continues
    int winner = 100;
    while (winner == 100) {
        winner = turn();
    }
    results(winner);
    return winner;
}

void Game::results(int winner) {
    // displays at the end
    // displays the stats
    cout << endl;
    cout << players[winner].getname() << " has won" << endl;
    cout << "Skip cards played " << playedcards.count(actionvalue) << endl;
    for (int i = 0; i < 2; i++) {
        cout << players[i].getname() << " played:";
        multimap<int, string>::iterator it;
        for (it = allcardsplayed.lower_bound(i); it != allcardsplayed.upper_bound(i); ++it) {
            cout << " " << it->second << ",";
        }
        cout << endl;
    }

}
void Game::welcome() {
    string tem;
    int input;
    cout << "Welcome To UNO!" << endl;
    cout << "To play Uno, be the first player to get rid of all your cards by matching your card to the top of the pile by color or number" << endl;
    cout << "At the start of the match you will receive 7 cards" << endl;
    cout << "Would You Like To Play Against A Bot? Or Play Two Players?" << endl;
    cout << "Type 1 For Bot, Type 2 For 2 Players" << endl;

    // checks if input is valid.
    bool valid = false;
    while (valid == false) {
        cin >> input;
        if (cin.fail() || input != 1 && input != 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please Type 1 or 2" << endl;
        } else {
            cin.ignore(10000, '\n');
            valid = true;
        }
    }
    // sets up both options for the game
    if (input == 1) {
        players[1].setname("Bot");
        bot = true;
        cout << "Enter Player 1 Name" << endl;
        getline(cin,tem);
        players[0].setname(tem);
        cout << "Got it! You are playing vs a bot" << endl;
    } else {
        for (int i = 0; i < 2; i++) {
            cout << "Enter Player " << i + 1 << " Name" << endl;
            getline(cin, tem);
            players[i].setname(tem);
        }
    }
}


bool Game::drawcard(int p) {
    Card c(0,0); // declares it
    if (deck.card(c) == false) { // deck.card() checks if the pile is empty 
        return false;
    }
    players[p].addcard(c); // adds the card to player class
    return true; // exits
}
#endif