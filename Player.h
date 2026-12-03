#ifndef PLAYER_H
#define PLAYER_H

class Player {
private:
    int startingEnergy;
    int energyPerRound;
    int chips;
    int matchNumber;
    int handSize;
public:
    Player();
    void setStartingEnergy(int energy);
    int getStartingEnergy() const;
    void setEnergyPerRound(int energy);
    int getEnergyPerRound() const;
    void setChips(int chips);
    int getChips() const;
    void addChips(int chips);
    void setMatchNumber(int number);
    int getMatchNumber() const;
    void setHandSize(int size);
    int getHandSize() const;
};

#endif