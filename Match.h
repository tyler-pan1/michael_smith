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
    // round number to display
    int roundNumber;
    // scale, player wins when damageDifference >= 10, loses when <= -10
    int damageDifference;
    // player energy to spend
    int energy;

    // string to relative path to background image
    std::string backgroundPath;

    // REWARD VARIABLES
    // += 1 when a card is played from hand (Hoarder)
    int cardsPlayed;
    // += 1 on each sacrifice (Pacifist)
    int sacrifices;
    // += playerKilled.size() after each combat (Perfectionist)
    int cardsLost;

    // STATS VARIABLES
    // player damage dealt to enemy in total
    int damDealt;
    // player damage taken in total
    int damTaken;

    // player's hand
    std::vector<Card> hand;

    // payout breakdown, computed when calculateReward is called
    PayoutBreakdown pob;

    /*
    Helper animation function
    Parameters:
        field: field to render
        playerSide: true if attacking card is on player side, false otherwise
        slot: index of attacking card slot (-1 if none)
        target: index of target of attacking card (-1 if none)
    Renders a single frame of the combat animation, calling render(), and
    field.renderField(playerSide, slot, target). 
    If there is an attacking card,
    it will draw the frame of the card moved up towards its target, and pause
    for a constant amount of time defined in Match.cpp
    if the attacking card is a spade, it will draw the card attacking its target
    by moving it up and in the direction of its target (if target is not in front),
    and will have a separate constant time used to show the spade card returning to
    its original position before attacking its next target
    */
    void animateFrame(const Field& field, bool playerSide, int slot, int target) const;
public:
    /*
    Match constructor. Takes energy as a parameter, setting this.energy = energy.
    Initializes roundNumber to 1, damageDifference to 0, and all stats/reward variables
    to 0.
    */
    Match(int energy);

    // ensures roundNumber = round
    void setRoundNumber(int round);
    // returns roundNumber
    int getRoundNumber() const;

    // ensures damageDifference += damage 
    void addDamage(int damage);
    // returns damageDifference
    int getDamageDifference() const;

    // ensures energy = amount
    void setEnergy(int amount);
    // returns energy
    int getEnergy() const;

    /*
    Big combat function, implementing all other combat functions to run
    a full combat cycle, containing:
        Player attacks, left to right
        Enemy queue advancement
        Enemy attacks, left to right
    also considering:
        Spades triple hit abilities
        hearts healing abilites
    Parameters:
        field: reference to field being used for combat
        playerKilled: vector which player cards will be added to
    Loops through player front row, left to right, getting targets for each,
    then attacking, adding damage to the scale if target is a null card,
    and animating a frame each time.
    Then advances enemy queue, and does the same.
    Applies hearts healing at end of round
    */
    void runCombat(Field& field, std::vector<Card>& playerKilled);

    // RENDERING
    /*
    Author: Josh
    Creates an FEHImage object using file_path, and draws it at (0,0),
    and closes it
    */
    void renderBackground(std::string file_path) const;
    /*
    Author: Josh
    Creates a temporary Gui object to write the player energy at predetermined
    coordinates.
    */
    void renderEnergy() const;
    /*
    Author: Josh
    Creates rectangles on the match green, green and red, representing
    the state of the "scale", or damageDifference. Draws 10 - damageDifference
    red rectangles for enemy health, 10 + damageDifference green rectangles
    for player health
    */
    void renderHealth() const;
    /*
    Author: Josh
    Loops through hand, drawing each card at a predetermined coordinate
    plus 18*the number of cards preceeding it in the loop.
    */
    void renderHand() const;
    /*
    Author: Josh
    Creates a temporary Gui object, using its writeNumber function to write
    the current roundNumber at a predetermined coordinate
    */
    void renderRoundNumber() const;

    /*
    Author: Josh
    Calls all other render functions in this order:
    renderBackground(backgroundPath);
    renderEnergy();
    renderHealth();
    renderHand();
    renderRoundNumber();
    */
    void render() const;

    // Apends the contents of the vector inCards to the end of hand
    void appendHand(const std::vector<Card>& inCards);
    // returns hand
    std::vector<Card> getHand() const;
    // ensures hand = inCards
    void setHand(const std::vector<Card>& inCards);

    // ensures hand.at(index).selected_ == true
    void highlightCard(int index);
    // loops through hand, ensures hand.at(index).selected_ == false for all index [0, hand.size())
    void unhighlightHand();

    // returns hand.at(cardIndex) and removes it from hand
    Card popCard(int cardIndex);

    /*
    returns enum constant under following conditions:
    Win: damageDifference >= 10
    None: -10 < damageDifference < 10
    Lose: damageDifference <= -10
    */
    WinLoseState getWinLoseState() const;
    /*
    Returns total reward value generated at end of round.
    Also populates this.pob with reward breakdown into individual components
    Formula:
        total = baseReward + (damageDifference - 10) + coins per gold * 
        goldCount + challenge reward amount * challenges completed
    Challenges (all placeholder values, x, can be found as constants in Match.cpp):
        Hoarder: play less than or equal to x cards
        Speedrunner: win in x rounds or less
        Pacifist: sacrifice no cards
        Perfectionist: have no cards die to enemy attacks
    */
    int calculateReward(int goldCount);
    // ensures cardsPlayed++
    void incrementCardsPlayed();
    // ensures sacrifices++
    void incrementSacrifice();
    // ensures cardsLost += count
    void addCardsLost(int count);

    // returns cardsPlayed
    int getCardsPlayed() const;
    // returns sacrifices
    int getSacrifices() const;
    // returns damDealt
    int getDamDealt() const;
    // returns damTaken
    int getDamTaken() const;

    // returns pob
    PayoutBreakdown getPayoutBreakdown() const;
};

#endif
