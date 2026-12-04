#ifndef MATCH_H
#define MATCH_H

#include "Card.h"
#include <string>
#include <vector>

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

    std::vector<Card> hand;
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
    void renderBackground(std::string file_path) const;
    void renderEnergy() const;
    void renderHealth() const;
    void renderHand() const;

    void render() const;

    void appendHand(const std::vector<Card>& inCards);
    std::vector<Card> getHand() const;
    void setHand(const std::vector<Card>& inCards);

    Card popCard(int cardIndex);
};

#endif
