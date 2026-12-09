#ifndef FIELD_H
#define FIELD_H

#include "Card.h"
#include <vector>

/*
Field (class)
Author: Tyler (wrote function unless specified)

Class for holding the "battlefield" for cards. Holds two enemy lanes 
and one player lane. Contains many functions necesary for combat and animation.

Sources:
    https://en.cppreference.com/cpp/header/stdexcept
    https://www.w3schools.com/cpp/cpp_vectors.asp
    https://cppreference.com/cpp/algorithm
    https://cplusplus.com/reference/string/string/
*/
class Field {
private:
    // Index 0 = leftmost, card array holding all player field cards
    Card playerFieldCards[4];
    // [0][0] = first row, leftmost, card array holding all enemy field cards
    Card opponentFieldCards[2][4];
    /*
    The card in attackers[slot] hits defenders[t] once.
    parameters:
        attackers: the attacking row (4 slots)
        defenders: the row being attacked (4 slots)
        behind: the row behind the defenders (4 slots), or nullptr if
        there is none
        killed: cards that die are added to the end of this vector
        slot: position of the attacking card
        t: position of the target slot
    Requires:
        0 <= slot < 4, 0 <= t < 4
    ensures:
        if attackers[slot] is a null card or has 0 attack: nothing changes,
            returns 0
        if defenders[t] is empty: returns the attacker's attack
        otherwise: defenders[t] takes the attack as damage, and 0 is returned
            if defenders[t] dies, it is added to killed and its slot is emptied
            overkill damage hits behind[t] if behind is not nullptr and
            behind[t] is not empty. if behind[t] dies, it is added to killed
            and its slot is emptied.
    */
    static int hitTarget(Card attackers[], Card defenders[], Card behind[], std::vector<Card>& killed, int slot, int t);
public:
    /*
    Default constructor, does nothing, and by default all slots in 
    playerFieldCards and opponentFieldCards are initialized to
    null cards
    */
    Field();
    /*
    Author: Josh
    ensures playerFieldCards[position] = card
    */
    void setPlayerFieldCard(int position, Card card);
    /*
    Author: Josh
    ensures opponentFieldCards[row][position] = card
    */
    void setOpponentFieldCard(int row, int position, Card card);
    /*
    Author: Josh
    returns playerFieldCards[position]
    */
    Card getPlayerFieldCard(int position) const;
    /*
    Author: Josh
    return opponentFieldCards[row][position]
    */
    Card getOpponentFieldCard(int row, int position) const;
    /*
    Author: Josh and Tyler
    Renders a field frame, with optional playerSide, target, and (attacking) slot dictating
    attacking card position in animations.
    Parameters (only used in case of animation):
        playerSide: true for the player's row, false for the enemy front row
        slot: index of attacking slot
        target: index of target of the card in attacking slot
    Requires:
        0 <= slot < 4, 0 <= target < 4
    ensures:
        if  all optional parameters are left default, all non null cards in field are 
            rendered in their respective slots
        if  optional parameters are set to non defaults, the player (playerSide) or 
            enemy (!playerSider) in slot will attack in direction of target
    */
    void renderField(bool playerSide = false, int slot = -1, int target = -1) const;
    /*
    Clears all cards in playerFieldCards and opponentFieldCards, reseting them
    to null cards. Saves all non-null cards in playerFieldCards before clearing
    and returns them in a vector
    */
    std::vector<Card> clear();
    // returns number of diamond cards in playerFieldCards
    int diamondCount() const;
    // returns Card at playerFieldCards[pos] and replaces it with a null card
    Card sacrifice(int pos);
    // returns number of gold cards in playerFieldCards
    int goldCount() const;

    /*
    Moves all queued enemy cards (opponentFieldCards[1]) into front row
    (opponentFieldCards[2]) if possible
    ensures:
        for all cards in opponentFieldCards[1][i], if opponentFieldCards[0][i].isNull(),
        where i = [0, 3], opponentFieldCards[0][i] = opponentFieldCards[1][i],
        and opponentFieldCards[1][i] = Card()
    */
    void advanceQueue();
    /*
    Applies heart mender ability (heals adjacent allied cards by 1, up to their startingHealth)
    ensures:
        for Card c at index i in any front row of the field, if its suit is hearts, heal 
        adjacent cards (i-1 and i+1 if in middle two slots, or i-1 if on right edge, or
        i+1 if on left edge)
    */
    void applyMender();
    /*
    Returns the slots that the card at slot will hit, in the order they are hit.
    Parameters:
        playerSide: true for the player's row, false for the enemy front row
        slot: position of the attacking card
    Requires:
        0 <= slot < 4
    ensures:
        returns an empty vector if the slot is empty or the card has 0 attack
        returns {slot - 1, slot, slot + 1}, limited to 0-3, if the card is Spades
        returns {slot} otherwise
    */
    std::vector<int> targets(bool playerSide, int slot) const;
    /*
    Player card at slot hits the enemy card in the front row at target once
    Parameters:
        slot: attacking slot
        target: slot being attacked
    Requires
        0 <= slot < 4, 0 <= target < 4
    basically just uses hitTarget for the player
    */
    int playerHit(int slot, int target);
    /*
    Enemy card at slot hits the player card at target once
    Parameters:
        slot: attacking slot
        target: slot being attacked
    Requires
        0 <= slot < 4, 0 <= target < 4
    basically just uses hitTarget for the player
    returns killed player cards to playerKilled
    */
    int enemyHit(int slot, int target, std::vector<Card>& playerKilled);

    void setSelectedIndex(int i);

    void clearSelected();
};

#endif