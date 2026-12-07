#ifndef PLAYER_H
#define PLAYER_H

#include "Deck.h"
/*
Player (class)
Author: Tyler (all functions)

Player object, storing the deck, starting energy, energy/round, coins, matchNumber, and handsize.
contains getters and setters for all integer variables as well as a getter for the deck reference.
Uses no parameter constructor. Uses Deck class.

Sources:
    https://en.cppreference.com/cpp/language/constructor
*/
class Player {
private:
    Deck deck; // player's deck
    int startingEnergy; // player's energy at start of match
    int energyPerRound; // player's energy gain per round
    int coins; // player's coins for shop use
    int matchNumber; // match number that is currently on
    int handSize; // amount of cards drawn to hand when starting and in upgrade packs
public:
    /*
    Player (constructor)

    Instantiates a player object and initializes all members to default values, all listed const ints
    in Player.cpp
    */
    Player();
    void setStartingEnergy(int energy);
    int getStartingEnergy() const;
    void setEnergyPerRound(int energy);
    int getEnergyPerRound() const;
    void setCoins(int coins);
    int getCoins() const;
    void addCoins(int coins);
    void setMatchNumber(int number);
    int getMatchNumber() const;
    void setHandSize(int size);
    int getHandSize() const;
    Deck& getDeck();
};

extern Player player;

#endif