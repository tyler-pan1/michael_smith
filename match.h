#ifndef MATCH_H
#define MATCH_H

#include "Card.h"
#include <string>

class Match
{
private:

    // Game Information
    int roundNumber;

    // Health
    int playerDamage;
    int opponentDamage;

    // Energy
    int energy;

    // Background
    std::string backgroundPath;

public:
    // CONSTRUCTOR
    Match();

    // GAME INFORMATION
    void setRoundNumber(int round);
    int getRoundNumber() const;

    // HEALTH
    void setPlayerDamage(int damage);
    void setOpponentDamage(int damage);
    int getPlayerDamage() const;
    int getOpponentDamage() const;

    // ENERGY
    void setEnergy(int amount);
    int getEnergy() const;

    // RENDERING
    void renderBackground(std::string file_path);
    void renderEnergy();
    void renderHealth();

    void render();

};

#endif
