#ifndef DECK_H
#define DECK_H

#include "Card.h"
#include <vector>

/*
Deck

A dynamic multiset-ish class, without a defined size, holding player cards
and managing drawing and adding cards.

function descriptions:
    Deck():
        no arg constructor for the class, initializes the deck object to hold
        the default cards
        ensures:
            this has 13 cards, one of each rank, all clubs

    Card drawCard():
        randomly chooses a card from within this, removes it from this, and
        returns it. throws error if empty
        requires:
            this is not empty
        ensures:
            returned Card was in this before execution
            this contains one fewer copy of the returned Card after execution

    void add(const Card& c):
        modifies this to contain the card c
        ensures:
            c is added to this (allowing duplicates)

    bool isEmpty() const:
        ensures:
            returns true if this contains no cards

    int size() const:
        ensures:
            returns the number of cards in this

    std::vector<Card> drawHand(int n):
        draws up to n cards from this and returns them. throws error if empty
        requires:
            this is not empty
            n >= 0
        ensures:
            returned hand has min(n, size() before execution) cards
            all returned cards are removed from this
*/

class Deck {
    public:
        Deck();
        Card drawCard();
        void add(const Card& c);
        void append(const std::vector<Card>& inCards);
        bool isEmpty() const;
        int size() const;
        std::vector<Card> drawHand(int n);
    private:
        std::vector<Card> cards_;
};

#endif