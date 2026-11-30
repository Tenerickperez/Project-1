#ifndef CARD_H
#define CARD_H
#include <iostream>
#include <map>
using namespace std;

class Card {
    private:
        int color;
        int value;
    public:
        Card(int c, int n) {
            color = c;
            value = n;
        };
        int getnum() const {return value;}
        int getcolor() const {return color;}
        string colorname(int ) const;
        string valuename(int ) const;
        string name() const;
};

string Card::colorname(int index) const {
    map<int, string> colors = {{0, "Red"}, {1, "Yellow"}, {2, "Green"}, {3, "Blue"}};
    return colors.at(index);
}

string Card::valuename(int index) const{
    string values[15] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12"};
    return values[index];
}

string Card::name() const{
    if (value >= 13) {
        return valuename(value);
    } else {
        return colorname(color) + " " + valuename(value);
    }
}
#endif