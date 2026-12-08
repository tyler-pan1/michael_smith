#ifndef RANDCARDGEN_H
#define RANDCARDGEN_H

#include "Card.h"
#include <vector>

/*
RandCardGen (class)
Author: Tyler (all functions)

Generator class, using RandomUtil and many constant weights defined in RandCardGen.cpp.
Main purpose is to generate random cards given a certain budget range. Uses an optional 
default constructor.

Sources:
    https://www.w3schools.com/cpp/cpp_vectors.asp
    https://en.cppreference.com/cpp/header/stdexcept
*/
class RandCardGen {
private:
    // modifier by which all non default modifier weights are multiplied
    float modifierFactor_;
    // vector holding all suit weights, in same order as enum class Suit (Card.h)
    std::vector<int> suitWeights_;
    // vector holding all enhancement weights, in same order as enum class Enhancement (Card.h)
    std::vector<int> enhancementWeights_;
    // vector holding all edition weights, in same order as enum class Edition (Card.h)
    std::vector<int> editionWeights_;
    // true if this is generating cards for the enemy
    bool forEnemy_;

    /*
    updates all 3 weight vectors, multiplying all non default modifier weights by modifierFactor_
    if forEnemy_ == true, will set stone weight to 0
    */
    void updateWeights();

    /*
    Loops through every rank, creating a Card c = Card(i, s, en, ed), where i is every value
    [1, 13], then getting c's budget, and if min <= budget <= max, adding it to a vector of
    acceptable ranks, which is return at the end of execution.
    requires:
        min <= max
    */
    std::vector<int> fittingRanks(Suit s, Enhancement en, Edition ed, int min, int max) const;
public:
    /*
    Instantiates a generator object with optional parameter modifierFactor, which is used to initalize
    the value of modifierFactor_. Other optional parameter forEnemy used to initalize forEnemy_
    throws std::logic_error if modifierFactor < 0
    */
    RandCardGen(float modifierFactor = 1.0, bool forEnemy = false);
    /*
    Generates and returns a card with a budget, so that min <= budget <= max.
    Rolls modifiers up to 3 times until at least one card in any rank satisfies
    the budget. 
    If, after rerolling twice, there has been no cards that satisfies
    the budget, then try with default configuration (Clubs, None, None), then if
    still no card fits the budget, retries with min = 1, then if still none, then
    returns a null card.
    Otherwise, if there is at least one card that satifies budget after any step, 
    returns a random card that satisfies budget.
    Requires:
        max >= 0, 
        max >= min
    throws std::logic_error if either requires clauses are violated
    */
    Card generateCard(int min, int max) const;
    /*
    sets modifierFactor_ = factor
    updates weights
    */
    void setModifierFactor(float factor);
    // returns modifierFactor_
    float getModifierFactor() const;
    /*
    sets modifierFactor_ = #modifierFactor_ + factor
    updates weights
    */
    void addModifierFactor(float factor);
};

#endif