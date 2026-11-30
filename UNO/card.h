#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <map>
using namespace std;


class Card {
    private:
        int color; // saves the color
        int value; // the num
        
    public:
        Card(int c, int n) { // constructor
            color = c;
            value = n;
        }
        int getnum() const {return value;}
        int getcolor() const {return color;}
        string colorname(int c) const;
        string valuename(int v) const;
        string name() const {
            return colorname(color) + " " + valuename(value);
        }
        bool isskip() {return value ==10; } // 10 = skip
};

string Card::colorname(int c) const{
    string cnames[4] = {"Red", "Yellow", "Green", "Blue"};
    return cnames[c];
}

string Card::valuename (int v) const {
        string vnames[11] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "Skip"};
        return vnames[v];
}

#endif