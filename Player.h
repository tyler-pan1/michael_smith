#ifndef PLAYER_H
#define PLAYER_H

#include "Deck.h"
class Player {
private:
    Deck deck;
    int startingEnergy;
    int energyPerRound;
    int coins;
    int matchNumber;
    int handSize;
public:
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