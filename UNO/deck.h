#ifndef DECK_H
#define DECK_H

#include <algorithm>
#include <iostream>
#include <deque>
#include <random>
#include <queue>
#include <stack>
using namespace std;
#include "card.h"

random_device ran; // used for shuffle

class Deck {
    private:
        deque<Card> cards; // list of all 84 cards
        queue<Card> pile; // pile of cards to distribute
        stack<Card> discard; // pile of cards to match
    public:
        Deck() {
            // pushes all 84 cards to card struct
            // the reason its 84 is because i didn't include draw 2, wild and etc...
            for (int c = 0; c < 4; c++) {
               cards.push_back(Card(c, 0)); 
               for (int v = 1; v <= 10; v++) {
                    cards.push_back(Card(c,v)); 
                    cards.push_back(Card(c,v));
               }
            };
            shuffle(cards.begin(), cards.end(), ran); // just shuffles all the cards
            for_each(cards.begin(), cards.end(), [this](Card & c) { // i got confused with the syntax 
                pile.push(c); // this just copies the shuffled cards into the draw pile
            });
        }
        void print_deck(); // prints every card in the deck
        void print_pile(); // prints the cards in draw pile
        Card flip(); // this flips the first card in the discard pile
        bool card(Card &); // draws a card from the pile
        Card& top() { 
            return discard.top(); // this just teturns the card on the top of discard pile
        }
        void removediscard(Card &c) {discard.push(c);} // puts a played card into the pile
};

bool Deck::card(Card &c) {
    // checks if the pile are empty
    if (pile.empty()) {
        return false;
        cout << "Pile Empty" << endl;
    }
    // gets the next card from the pile
    c = pile.front();
    pile.pop();
    return true;
}

void Deck::print_deck() {
    // just prints the whole deck
    for (deque<Card>::const_iterator it = cards.begin(); it != cards.end(); ++it) {
        cout << it->name() << endl;
    };
}

void Deck::print_pile() {
    //prints the draw pile
    queue<Card> copy = pile;       
    while (copy.empty() == false) {
        cout << copy.front().name() << endl;
        copy.pop();                 
    }
}
Card Deck::flip() {
    // this just takes the first card of the draw pile and places it into discard
    // this starts the game
    Card c = pile.front();
    pile.pop();
    discard.push(c);
    return c;
}
#endif