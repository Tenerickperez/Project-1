#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <list>
#include "player.h"
#include "deck.h"
#include <queue>
#include <set>
#include <map>
using namespace std;

class Game {
    public: 
        Game() {
            phasesi = {"1 Set of 2 ", "1 Set Of 3", "1 Run Of 2", "1 Run of 3"};
            phases = {"S2", "S2R2", "S2R3", "R5", "R6"};
        }
    void welcome();
    void phasesinfo();
    bool drawcard(int p);
    int start();
    void results(int);
    int turn();
    void turninfo(int p);
    void phasedesc(int index);
    bool checkcard(int, list<Card>);
    bool findset(list<Card> &, int);
    bool findrun(list<Card> &hand, int);
    private:
        Deck deck;
        list<string> phasesi;
        list<string> phases;
        player players[2]; // two players
        queue<int> turnorder;
        bool turndone = false;
        list<string> response = {"Y", "y", "N", "n"};
};

void Game::welcome() {
    string input;
    cout << "Welcome to Phase 4!" << endl;
    cout << "Finish all 4 phases before your opponent to win." << endl;
    cout << "Every turn you receive a card" << endl;
    cout << "This Game Is Two Players" << endl;
    cout << "Here is a list of the 4 phases, a set is a group of cards with the same number. A run is just numbers in ascending or decending order" << endl;
    phasesinfo();
    for (int i = 0; i < 2; i++) {
        cout << "Enter Player " << i + 1 << " name" << endl;
        cin >> input;
        players[i].setname(input);
    }

}
void Game::phasesinfo() {
    int n  = 1;
    for (auto it = phasesi.begin(); it != phasesi.end(); ++it) {
        cout << "Phase " << n << ". (" << *it << ")" ;
        n++;
    }
    cout << endl;
}

bool Game::drawcard(int p) {
    Card c(0, 0); 
    if (deck.card(c) == false) {
        return false;
    }
    players[p].addcard(c);
    return true;
}

int Game::start() {
    for (int i = 0; i < 10; i++) {
        drawcard(0);
        drawcard(1);
    }
    turnorder.push(0);
    turnorder.push(1);

    int winner = -100;
    while (winner == -100) {
        winner = turn();
    }
    results(winner);
    return winner;
};

bool Game::checkcard(int phase, list<Card> hand) {
    bool found = false;
    if (phase == 0) {
        found = findset(hand, 2);
    } else if (phase == 1) {
        found = findset(hand, 3);
    } else if (phase == 2){
        found = findrun(hand, 2);
    } else if (phase == 3){
        found = findrun(hand,3);
    }
    return found;
}

bool Game::findrun(list<Card> &hand, int size) {
    bool found = false;
    for (list<Card>::const_iterator a = hand.begin(); a != hand.end(); ++a) {
        int start = a->getnum();
        bool all = true;
        for (int i = start; i < start + size; i++) {
            bool has = false;
            for (list<Card>::const_iterator b = hand.begin(); b != hand.end(); ++b) {
                if (b->getnum() == i) {
                    has = true;
                }
            }
            if (has == false) {
                all = false;
            }
        }
        if (all == true) {
            found = true;
        }
    }
    return found;
}
bool Game::findset(list<Card> &hand, int size) {
    bool found = false;
    for (list<Card>::iterator a = hand.begin(); a != hand.end(); ++a) {
        int same = 0;
        for (list<Card>::iterator b = hand.begin(); b != hand.end(); ++b) {
            if (b->getnum() == a->getnum()) {
                same++;
            }
        }
        if (same >= size) {
            found = true;
        }
    }
    return found;
}
int Game::turn() {
    string r;
    int c = turnorder.front();
    turnorder.pop();
    turnorder.push(c);
    player &p = players[c];
    int winner = -100;
    turndone = false;
    
    Card card(0,0);
    turninfo(c);
    if (turndone == false) {
        cout << "Do have enough cards to finish your phase? (N/Y)" << endl;
        cin >> r;
        if (r == "n" || r == "N") {
            if (drawcard(c) == true) {
                cout << "You have drawn a card" << endl;
                turndone = true;
            }
        } else if (r == "Y" || r == "y") {
            if (checkcard(p.getphase(), p.gethand()) == true) {
                cout << "Phase " << p.getphase() + 1 << " complete" << endl;
                p.nextphase();
                if (p.getphase() == 4) {
                    winner = c;
                } else {
                    p.gethand().clear();
                    for (int i = 0; i < 10; i++) {
                        drawcard(c);
                    }
                    cout << "You got brand new cards" << endl;
                } 
            } else {
                cout << "You don't have the cards for your phase yet" << endl;
                cout << "You have lost your chance to draw a card" << endl;
            }
            turndone = true;
        } else {
            cout << "Invalid Choice" << endl;
        }
    }
    return winner;
}
void Game::results(int w) {
    cout << endl;
    cout << players[w].getname() << " has won the game" << endl;
}

void Game::phasedesc(int i) {
    if (i < phasesi.size()) {
        auto it = phasesi.begin();
        advance(it, i);
        cout << *it ;
    }
}

void Game::turninfo(int p) {
    player &one = players[p];
    cout << endl;
    int tem = one.getphase();
    cout << one.getname() << "'s Phase = " << tem + 1 << "(";
    phasedesc(tem);
    cout << ")" << endl;
    cout << one.getname() << "'s hand" << endl;

    list<Card> &hand = one.gethand();
    int n = 1;
    for (list<Card>::const_iterator it = hand.begin(); it != hand.end(); ++it) {
        cout << "  " << n << ". " << it->name() ;
        n++;
    }
    cout << endl;
}


#endif