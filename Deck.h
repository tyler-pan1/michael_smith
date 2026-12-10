#ifndef DECK_H
#define DECK_H

#include "Card.h"
#include <vector>

/*
Deck (class)
Author: Tyler (all functions)

Contains player cards in a vector, and has numerous helper functions to make
deck manipulation easier. Uses one default constructor.

Sources:
    https://en.cppreference.com/cpp/header/stdexcept
    https://www.w3schools.com/cpp/cpp_vectors.asp
*/
class Deck {
public:
    /*
    initializes cards_ to the starting deck, ranks [1, 13],
    all clubs, no enhancement, and no edition
    */
    Deck();
    /*
    returns a random card from cards_, removing it
    from cards_ after the fact.
    Requires:
        !cards_.isEmpty() 
    throws std::logic_error if requires is not met
    */
    Card drawCard();
    /*
    adds Card c to cards_
    */
    void add(const Card& c);
    // appends inCards to the end of cards_
    void append(const std::vector<Card>& inCards);
    // returns cards_.isEmpty()
    bool isEmpty() const;
    // returns cards_.size() cast as an int
    int size() const;
    /*
    draws up to n cards from cards_, and returns the vector
    containing drawn cards. if n > size(), this method will
    draw until size() == 0 then return the drawn cards
    */
    std::vector<Card> drawHand(int n);

    void printDeck(); 
private:
    // actual vector container for all cards in the deck
    std::vector<Card> cards_;
};

#endif