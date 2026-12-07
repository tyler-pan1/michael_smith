#ifndef UPGRADE_H
#define UPGRADE_H

#include "Card.h"
/*
UpgradeType (enum class)
Author: Tyler

Holds different types of upgrades that can be applied to cards and appear in upgrade packs
HealthUp, AttackUp, CostDown - Moves their respective stats up or down, as indicated in their names
RankUp, RankDown - adds or subtracts 1 from the rank of a card, wrapping (A <--> K)
Chaos - unpredictably changes card values at random, +/- 1 on quantitative card values
        with a chance to also change enhancement, and add an edition if the card doesn't
        already have one. Weights and chances are constants in Upgrade.cpp
MakeStone, MakeGlass, MakeGold - sets a card enhancement to Stone, Glass, or Gold
RandomEdition - makes a card of Edition::None any random edition with different weights (in Upgrade.cpp)
Delete - The card is not drawn back into the deck, effectively removed

Sources:
    https://en.cppreference.com/cpp/language/enum
*/
enum class UpgradeType {
    HealthUp, AttackUp, CostDown,
    RankUp, RankDown, Chaos,
    MakeStone, MakeGlass, MakeGold, RandomEdition,
    Delete
};

/*
Upgrade (namespace)
Author: Tyler (all functions)

Contains helper functions used for upgrading cards.
Holds no data, functions are called directly

Sources: 
    https://www.geeksforgeeks.org/cpp/namespace-in-c/
*/
namespace Upgrade {
    /*
    canApply

    returns true if t can be applied to c, false otherwise
    Parameters:
        t - upgrade type to check
        c - card to check
    requires:
        c is not a null card
    ensures:
        returns false if bonus > maxBonus, card already has enhancement
        of type t, or if card has edition (RandomEdition), true otherwise.
    throws std::logic error if c is null
    */
    bool canApply (UpgradeType t , const Card& c);

    /*
    apply

    applies the upgrade t to card c
    Parameters:
        t - upgrade type
        c - card to upgrade
    requires:
        c is not a null card
        canApply(t, c) == true
    ensures:
        upgrade type t, as described in documentation for UpgradeType, is applied
        to c
    throws std::logic error if c is null
    throws std::logic error if canApply(t, c) == false
    */
    void apply(UpgradeType t, Card& c);
} // namespace Upgrade


#endif