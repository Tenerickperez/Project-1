#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include <iostream>
using namespace std;
#include "card.h"

class player {
    public :
        void setname(string name); 
        string getname();
        void addcard(const Card& c) { // pushes a card to hand
            hand.push_back(c);
        }
        void printhand() const {
            // prints whole deck
            for (list<Card>::const_iterator it = hand.begin(); it != hand.end(); ++it) {
                 cout << it->name() << endl;
            }
        }
        list<Card>& gethand() {return hand;}
        Card removecard(int);
        Card getcard(int);
        int count() {return hand.size();}
    private:
        string name;
        list<Card> hand;
};

Card player::getcard(int index) {
    // acesses the card in the index
    list<Card>::iterator l = hand.begin();
    advance(l, index);
    return *l;
}

Card player::removecard(int index) {
    // removes the card in the index
    list<Card>::iterator l = hand.begin();
    advance(l, index);
    Card c = *l;
    hand.erase(l);
    return c;
}

void player::setname(string n) {
    name = n;
}

string player::getname() {
    return name;
}
#endif