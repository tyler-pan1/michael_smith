#ifndef PLAYER_H
#define PLAYER_H

#include "Deck.h"

// tracks how many permanent upgrades have been purchased
struct PermanentUpgradePurchases {
    int baseEnergy;
    int energyPerRound;
    int handSize;
};

/*
Player (class)
Author: Tyler (all functions)

Player object, storing the deck, starting energy, energy/round, coins, matchNumber, and handsize.
contains getters and setters for all integer variables as well as a getter for the deck reference.
Uses a default constructor.

Sources:
    https://en.cppreference.com/cpp/language/constructor
    https://learn.microsoft.com/en-us/cpp/cpp/extern-cpp?view=msvc-170
    https://en.cppreference.com/cpp/header/stdexcept
*/
class Player {
private:
    // player's deck
    Deck deck;
    // player's energy at start of match
    int startingEnergy; 
    // player's energy gain per round
    int energyPerRound; 
    // player's coins for shop use
    int coins; 
    // match number that is currently on
    int matchNumber; 
    // amount of cards drawn to hand when starting and in upgrade packs
    int handSize;
public:
    /*
    Instantiates a player object and initializes all members to default values, all listed const ints
    in Player.cpp. Deck is initalized by the Deck default constructor. pup initializes all members to 0
    */
    Player();

    /*
    sets this.startingEnergy = energy
    */
    void setStartingEnergy(int energy);

    /*
    returns this.startingEnergy
    */
    int getStartingEnergy() const;

    /*
    sets this.energyPerRound = energy
    */
    void setEnergyPerRound(int energy);

    /*
    returns this.startingEnergy
    */
    int getEnergyPerRound() const;

    /*
    sets this.coins = coins
    */
    void setCoins(int coins);

    /*
    returns this.coins
    */
    int getCoins() const;

    /*
    sets this.coins = #this.coins + coins
    */
    void addCoins(int coins);

    /*
    sets this.matchNumber = number
    */
    void setMatchNumber(int number);

    /*
    returns this.matchNumber
    */
    int getMatchNumber() const;

    /*
    sets this.handSize = size
    */
    void setHandSize(int size);

    /*
    returns this.handSize
    */
    int getHandSize() const;

    // returns a reference to this.deck
    Deck& getDeck();

    /*
    calculates all members of a PermanentUpgradePurchases struct
    using current variables and starting constants, and returns it
    */
    PermanentUpgradePurchases getUpgradePurchaseCount() const;
};

// make player instance global among all classes
extern Player player;

#endif