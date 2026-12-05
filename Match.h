#ifndef MATCH_H
#define MATCH_H

#include "Card.h"
#include <string>
#include <vector>
enum class WinLoseState {
    Win,
    None,
    Lose
};

class Match
{
private:
    // Game Information
    int roundNumber;

    // Health
    int damageDifference;

    // Energy
    int energy;

    // Background
    std::string backgroundPath;

    std::vector<Card> hand;
public:
    // CONSTRUCTOR
    Match(int energy);

    // GAME INFORMATION
    void setRoundNumber(int round);
    int getRoundNumber() const;

    // HEALTH
    void addDamage(int damage);
    int getDamageDifference() const;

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

    void highlightCard(int index);
    void unhighlightHand();

    Card popCard(int cardIndex);

    WinLoseState getWinLoseState() const;
};

#endif
