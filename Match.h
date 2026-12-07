#ifndef MATCH_H
#define MATCH_H

#include "Card.h"
#include "Field.h"
#include <string>
#include <vector>
/*
WinLoseState (enum class)
Author: Tyler

Each constant represents either: 
Win (damageDifference >= 10)
None (-10 < damage < 10)
Lose (damageDifference <= -10)
*/
enum class WinLoseState {
    Win,
    None,
    Lose
};

/*
PayoutBreakdown (struct)
Author: Tyler

Holds coin payout data for display on the win screen
*/
struct PayoutBreakdown {
    int base;
    int overkill;
    int gold;
    int speedrunner;
    int pacifist;
    int hoarder;
    int perfectionist;
    int total;
};

/*
Match (class)
Author: Tyler (wrote function unless specified)

Class for handling parts of combat, statistics, rewards, rendering, and animation.
Used to render main match background and information other than field cards.
Holds the player hand, energy, damage, and statistics variables during combat.


Sources:
    https://www.w3schools.com/cpp/cpp_vectors.asp
    https://cplusplus.com/reference/string/string/
    https://u.osu.edu/fehproteus/programming-syntax/lcd/
    https://u.osu.edu/fehproteus/programming-syntax/image/
    https://u.osu.edu/fehproteus/programming-syntax/utility/
*/
class Match {
private:
    // Game Information
    int roundNumber;
    // Health
    int damageDifference;
    // Energy
    int energy;
    // Background
    std::string backgroundPath;
    // Challenge helpers
    int cardsPlayed;   // += 1 when a card is played from hand (Hoarder)
    int sacrifices;    // += 1 on each sacrifice (Pacifist)
    int cardsLost;     // += playerKilled.size() after each combat (Perfectionist)
    // Stats variables
    int damDealt;
    int damTaken;
    // player's hand
    std::vector<Card> hand;
    //payout breakdown
    PayoutBreakdown pob;
    // helper animate
    void animateFrame(const Field& field, bool playerSide, int slot, int target) const;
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

    // COMBAT
    void runCombat(Field& field, std::vector<Card>& playerKilled);

    // RENDERING
    void renderBackground(std::string file_path) const;
    void renderEnergy() const;
    void renderHealth() const;
    void renderHand() const;
    void renderRoundNumber() const;

    void render() const;

    // hand management
    void appendHand(const std::vector<Card>& inCards);
    std::vector<Card> getHand() const;
    void setHand(const std::vector<Card>& inCards);

    void highlightCard(int index);
    void unhighlightHand();

    Card popCard(int cardIndex);

    WinLoseState getWinLoseState() const;
    // reward functions
    int calculateReward(int goldCount);
    void incrementCardsPlayed();
    void incrementSacrifice();
    void addCardsLost(int count);

    //getters for stats
    int getCardsPlayed() const;
    int getSacrifices() const;
    int getDamDealt() const;
    int getDamTaken() const;

    PayoutBreakdown getPayoutBreakdown() const;
};

#endif
