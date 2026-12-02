#include "Card.h"
#include <FEHImages.h>
#include <stdexcept>
#include <string>

namespace {

struct Stats {
    int cost;
    int attack;
    int health;
};

// index = rank - 1, format: {cost, attack, health}
const Stats BASE_STATS[13] = {
    {8, 9,  8},  // A - 1
    {1, 1,  3},  // 2
    {1, 2,  1},  // 3
    {2, 1,  6},  // 4
    {2, 2,  4},  // 5
    {2, 3,  2},  // 6
    {3, 3,  5},  // 7
    {3, 5,  2},  // 8
    {4, 2, 10},  // 9
    {4, 6,  2},  // 10
    {5, 3, 11},  // J - 11
    {5, 7,  3},  // Q - 12
    {6, 7,  6},  // K - 13
};

// enhancement multipliers in percent, format: {cost, attack, health}.
const Stats ENHANCEMENT_PERCENT[4] = {
    {100, 100, 100},  // none
    { 50,   0, 200},  // stone
    {100, 150,  50},  // glass
    {100, 100, 100},  // gold
};

// flat changes from editions, format: {cost, attack, health}
const Stats EDITION_CHANGE[4] = {
    { 0, 0, 0},  // none
    { 0, 1, 1},  // foil
    {-2, 0, 0},  // holographic
    {-2, 1, 1},  // polychrome
};

// flat changes from suits, format: {cost, attack, health}
const Stats SUIT_CHANGE[4] = {
    { 0,  0,  0},  // clubs
    { 0, -1,  0},  // hearts
    { 0, -1, -1},  // diamonds
    { 1,  0, -1},  // spades
};

const int SPADES_ATTACK_PERCENT = 50;

// returns the pointer to table entry for rank, or throws if rank is out of range
const Stats& baseStats(int rank) {
    if (rank < 1 || rank > 13) {
        throw std::invalid_argument("rank must be between 1 and 13");
    }
    return BASE_STATS[rank - 1];
}

// multiplies value by percent / 100, rounding down (value never negative)
int applyPercent(int value, int percent) {
    return value * percent / 100;
}

FEHImage& backImage(Enhancement e) {
    static FEHImage backs[4];
    static bool loaded = false;
    if (!loaded) {
        backs[0].Open("img/back_none.png");
        backs[1].Open("img/back_stone.png");
        backs[2].Open("img/back_glass.png");
        backs[3].Open("img/back_gold.png");
        loaded = true;
    }
    return backs[static_cast<int>(e)];
}

FEHImage& frontImage(Suit suit, int rank) {
    static FEHImage fronts[4][13];
    static bool loaded = false;
    if (!loaded) {
        // same order as enum class Suit {Clubs, Hearts, Diamonds, Spades}
        const char suitLetter[4] = {'c', 'h', 'd', 's'};
        for (int s = 0; s < 4; s++) {
            for (int r = 1; r <= 13; r++) {
                std::string file = std::string("img/") + suitLetter[s] +
                                   std::to_string(r) + ".png";
                fronts[s][r - 1].Open(file.c_str());
            }
        }
        loaded = true;
    }
    return fronts[static_cast<int>(suit)][rank - 1];
}

FEHImage& editionImage(Edition e) {
    static FEHImage editions[3];
    static bool loaded = false;
    if (!loaded) {
        editions[0].Open("img/foil.png");
        editions[1].Open("img/back_holographic.png");
        editions[2].Open("img/back_polychrome.png");
        loaded = true;
    }
    return editions[static_cast<int>(e) - 1];
}

} // namespace ends

Card::Card(int rank, Suit suit, Enhancement enhancement, Edition edition)
    : rank_(rank), suit_(suit), health_(0), attackBonus_(0), healthBonus_(0),
      costBonus_(0), edition_(edition), enhancement_(enhancement) {
    baseStats(rank);
    resetHealth();
    isNull_ = false;
}

Card::Card() : isNull_(true), rank_(1){}

bool Card::isNull() const{
    return isNull_;
}

int Card::getAttack() const {
    if (enhancement_ == Enhancement::Stone) {
        return 0;  // stone cards never attack, even with bonuses or editions
    }
    int e = static_cast<int>(enhancement_);
    int ed = static_cast<int>(edition_);
    int s = static_cast<int>(suit_);

    int attack = applyPercent(baseStats(rank_).attack, ENHANCEMENT_PERCENT[e].attack)
                 + attackBonus_ + EDITION_CHANGE[ed].attack + SUIT_CHANGE[s].attack;
    if (attack < 0) {
        attack = 0;
    }

    // spades halves everything, but halving alone never takes a card to 0
    if (suit_ == Suit::Spades && attack > 0) {
        attack = applyPercent(attack, SPADES_ATTACK_PERCENT);
        if (attack < 1) {
            attack = 1;
        }
    }
    return attack;
}

int Card::getStartingHealth() const {
    int e = static_cast<int>(enhancement_);
    int ed = static_cast<int>(edition_);
    int s = static_cast<int>(suit_);

    int health = applyPercent(baseStats(rank_).health, ENHANCEMENT_PERCENT[e].health)
                 + healthBonus_ + EDITION_CHANGE[ed].health + SUIT_CHANGE[s].health;
    if (health < 1) {
        health = 1;
    }
    return health;
}

int Card::getCost() const {
    int e = static_cast<int>(enhancement_);
    int ed = static_cast<int>(edition_);
    int s = static_cast<int>(suit_);

    int cost = applyPercent(baseStats(rank_).cost, ENHANCEMENT_PERCENT[e].cost)
               + costBonus_ + SUIT_CHANGE[s].cost;
    if (cost < 1) {
        cost = 1;
    }

    // only editions can make a card free
    cost += EDITION_CHANGE[ed].cost;
    if (cost < 0) {
        cost = 0;
    }
    return cost;
}

void Card::resetHealth() {
    health_ = getStartingHealth();
}

int Card::takeDamage(int damage) {
    if (damage < 0) {
        throw std::invalid_argument("damage must be >= 0");
    }
    int result = 0;
    if (health_ - damage < 0) {
        result = damage - health_;
        health_ = 0;
    }
    else {
        health_ -= damage;
    }
    return result;
}

void Card::draw(int x, int y) const {
    backImage(enhancement_).Draw(x, y);
    frontImage(suit_, rank_).Draw(x, y);
    if (edition_ != Edition::None) {
        editionImage(edition_).Draw(x, y);
    }
}

int Card::getHealth() const {
    return health_;
}

void Card::setHealth(int health) {
    if (health < 0) {
        throw std::invalid_argument("health must be >= 0");
    }
    health_ = health;
}

int Card::getRank() const {
    return rank_;
}

void Card::setRank(int rank) {
    baseStats(rank);  // throws before any change if rank is invalid
    rank_ = rank;
    resetHealth();
}

int Card::getAttackBonus() const {
    return attackBonus_;
}

void Card::setAttackBonus(int attackBonus) {
    attackBonus_ = attackBonus;
    resetHealth();
}

int Card::getHealthBonus() const {
    return healthBonus_;
}

void Card::setHealthBonus(int healthBonus) {
    healthBonus_ = healthBonus;
    resetHealth();
}

int Card::getCostBonus() const {
    return costBonus_;
}

void Card::setCostBonus(int costBonus) {
    costBonus_ = costBonus;
    resetHealth();
}

Edition Card::getEdition() const {
    return edition_;
}

void Card::setEdition(Edition edition) {
    edition_ = edition;
    resetHealth();
}

Suit Card::getSuit() const {
    return suit_;
}

void Card::setSuit(Suit suit) {
    suit_ = suit;
    resetHealth();
}

Enhancement Card::getEnhancement() const {
    return enhancement_;
}

void Card::setEnhancement(Enhancement enhancement) {
    enhancement_ = enhancement;
    resetHealth();
}