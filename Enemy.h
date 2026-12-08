#ifndef ENEMY_H
#define ENEMY_H

#include "Field.h"
#include "RandCardGen.h"

/*
Enemy (class)
Author: Tyler (all functions)

Adaptable enemy class, increasing in difficulty with higher matchNumber.
Used to fill enemy field slots given a scaling budget.

Sources:
    https://www.w3schools.com/cpp/cpp_vectors.asp
    https://cppreference.com/cpp/algorithm
*/
class Enemy {
public:
    /*
    Enemy constructor. 
    All variables in SCREAMING_SNAKE_CASE in this documentation
    can be assumed to be constants declared in Enemy.cpp
    Initializes matchNumber_ to matchNumber
    instantiates generator_(mf, true) where
    mf = 1 + (matchNumber_ - 1) * MODIFIER_FACTOR_PER_MATCH
    initializes budget_ and budgetPerRound_ according to the following formulas:
    budget_ = BASE_STARTING_BUDGET + STARTING_BUDGET_GROWTH_PER_MATCH * (matchNumber_ - 1);
    budgetPerRound_ = BASE_BUDGET_PER_ROUND + (matchNumber_ - 1)/MATCHES_PER_ONE_BUDGET_PER_ROUND_GROWTH;
    */
    Enemy(int matchNumber);
    /*
    Populates the enemy front row using generator_ and budget_.
    Calculates min and max parameters for generator_.generateCards(min, max)
    with the following formulas
    min = budget_ / empty slots / 2
    max = budget_
    Subtracts the generated card's budget from budget_ each card
    Loops until there are no empty slots left, or if gemerateCards returns a null card.
    Cards generated from generateCards are placed using a scoring system into an empty slot,
    defined in scoreSlot in Enemy.cpp
    */
    void placeStartingCards(Field& field);
    /*
    Populates the enemy queue row using generator_ and budget_.
    Calculates min and max parameters for generator_.generateCards(min, max)
    with the following formulas
    min = budget_ / empty slots / 2
    max = budget_
    Loops through enemy back row, and saves indicies of empty slots
    Subtracts the generated card's budget from budget_ each card
    Loops until there are no empty slots left, or if gemerateCards returns a null card.
    Cards generated from generateCards are placed using a scoring system into an empty slot,
    defined in scoreSlot in Enemy.cpp
    */
    void placeQueueCards(Field& field);
private:
    // current match number, from player
    int matchNumber_;
    // enemy current budget
    int budget_;
    // enemy budget gain per round
    int budgetPerRound_;
    // enemy random card generator (RandCardGen instance)
    RandCardGen generator_;
    // minimum value used to generate cards
    int minCardValue_;
};
#endif
