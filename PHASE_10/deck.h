#ifndef DECK_H
#define DECK_H

#include <iostream>
#include <random>
#include <deque>
#include <queue>
#include <stack>
#include "card.h"
#include <algorithm>
using namespace std;

random_device ran; // used for shuffle

class Deck {
    private:
        deque<Card> cards;
        queue<Card> pile;
    public:
        Deck() {
            for (int c = 0; c < 4; c++) {
                for (int v = 1; v <= 12; v++) {
                    cards.push_back(Card(c, v));
                    cards.push_back(Card(c, v));
                }
            }
            shuffle(cards.begin(), cards.end(), ran); 
            for_each(cards.begin(), cards.end(), [this](Card & c) {
                pile.push(c); 
            });
        }
        bool card(Card &);
};

bool Deck::card(Card &c) {
    if (pile.empty()) {
        cout << "Pile Is Empty!" << endl;
        return false;
    }
    c = pile.front();
    pile.pop();
    return true;
}

#endif