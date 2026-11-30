#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include "card.h"
using namespace std;

class player {
    public: 
        void setname(string);
        string getname();
        void addcard(const Card &c) {
            hand.push_back(c);
        }
        list<Card> &gethand() {return hand;}
        Card removecard(int);
        Card getcard(int);
        int count() {return hand.size();}
        int getphase() {return phase;}
        void nextphase() {phase++;}
    private:
        string name;
        list<Card> hand;
        int phase = 0;
};

string player::getname() {
    return name;
}
void player::setname(string n) {
    name = n;
}

Card player::getcard(int index) {
    list<Card>::iterator l = hand.begin();
    advance(l, index);
    return *l;
}

Card player::removecard(int index) {
    list<Card>::iterator l = hand.begin();
    advance(l, index);
    Card c = *l;
    hand.erase(l);
    return c;
}


#endif