#include "Card.h"
#include <FEHImages.h>
#include <stdexcept>
#include <string>

namespace {

// struct containing card stats/ stats changes
struct Stats {
    int cost;
    int attack;
    int health;
};

// index = rank - 1, format: {cost, attack, health}, base stats for each rank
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
        throw std::logic_error("rank must be between 1 and 13");
    }
    return BASE_STATS[rank - 1];
}

// multiplies value by percent / 100, rounding down (value never negative)
int applyPercent(int value, int percent) {
    return value * percent / 100;
}

/*
returns reference to FEHImage object that is loaded with the back for e
written to improve efficiency, loads image objects once and recalls everytime
they are needed
*/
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

/*
returns reference to FEHImage object that is loaded with the suit and rank
written to improve efficiency, loads image objects once and recalls everytime
they are needed
*/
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

/*
returns reference to FEHImage object that is loaded with the seal for e
written to improve efficiency, loads image objects once and recalls everytime
they are needed
*/
FEHImage& editionImage(Edition e) {
    static FEHImage editions[3];
    static bool loaded = false;
    if (!loaded) {
        editions[0].Open("img/foil.png");
        editions[1].Open("img/holographic.png");
        editions[2].Open("img/polychrome.png");
        loaded = true;
    }
    return editions[static_cast<int>(e) - 1];
}

/*
returns reference to FEHImage object that is loaded with the requested color and number
written to improve efficiency, loads image objects once and recalls everytime
they are needed
*/
FEHImage& colorNumberImage(char color, int number) {
    if ((color != 'r' && color != 'g' && color != 'b') || number >= 10 || number < 0) {
        throw std::logic_error(std::string("inaccessible color or number attempted to be accessed: ") + std::to_string(number));
    }
    static FEHImage r[10];
    static FEHImage g[10];
    static FEHImage b[10];
    static bool loaded = false;
    if (!loaded) {
        std::string filePath;
        for (int i = 0; i < 10; i++) {
            filePath =  std::string("img/fonts/r") + std::to_string(i).c_str()
                        + std::string(".png");
            r[i].Open(filePath.c_str());
            filePath =  std::string("img/fonts/g") + std::to_string(i).c_str()
                        + std::string(".png");
            g[i].Open(filePath.c_str());
            filePath =  std::string("img/fonts/b") + std::to_string(i).c_str()
                        + std::string(".png");
            b[i].Open(filePath.c_str());
        }
        loaded = true;
    }
    switch (color)
    {
    case 'r':
        return r[number];
    case 'g':
        return g[number];
    case 'b':
        return b[number];
    }
}

/*
returns reference to FEHImage object that is loaded with the highlight
written to improve efficiency, loads image objects once and recalls everytime
they are needed
*/
FEHImage& highlightImage() {
    static FEHImage highlight;
    static bool loaded = false;
    if (!loaded) {
        highlight.Open("img/back_highlight.png");
        loaded = true;
    }
    return highlight;
}

/*
returns reference to FEHImage object that is loaded with the disabled cover
written to improve efficiency, loads image objects once and recalls everytime
they are needed
*/
FEHImage& greyOutImage() {
    static FEHImage greyout;
    static bool loaded = false;
    if (!loaded) {
        greyout.Open("img/disabled.png");
        loaded = true;
    }
    return greyout;
}

} // namespace ends

Card::Card(int rank, Suit suit, Enhancement enhancement, Edition edition)
    : rank_(rank), suit_(suit), health_(0), attackBonus_(0), healthBonus_(0),
      costBonus_(0), edition_(edition), enhancement_(enhancement), selected_(false), greyout_(false) {
    baseStats(rank);
    resetHealth();
    isNull_ = false;
}

Card::Card() : isNull_(true), rank_(1), selected_(false){}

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

int Card::costWithEnhancement(Enhancement e) const {
    int ei = static_cast<int>(e);              // was static_cast<int>(enhancement_)
    int ed = static_cast<int>(edition_);
    int s = static_cast<int>(suit_);

    int cost = applyPercent(baseStats(rank_).cost, ENHANCEMENT_PERCENT[ei].cost)
               + costBonus_ + SUIT_CHANGE[s].cost;
    if (cost < 1) cost = 1;

    cost += EDITION_CHANGE[ed].cost;           // only editions can make a card free
    if (cost < 0) cost = 0;
    return cost;
}

int Card::getCost() const {
    return costWithEnhancement(enhancement_);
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
    if (selected_) highlightImage().Draw(x,y);
    frontImage(suit_, rank_).Draw(x, y);
    if (edition_ != Edition::None) {
        editionImage(edition_).Draw(x, y);
    }
    int atta = getAttack();
    int heal = getHealth();
    int cost = getCost();
    if (atta <= 9) {
        colorNumberImage('r', atta).Draw(x, y + 26); // attack: bottom right
    }
    else {
        colorNumberImage('r', atta / 10).Draw(x, y + 26); // attack: bottom right
        colorNumberImage('r', atta % 10).Draw(x + 4, y + 26); // attack: bottom right
    }
    if (heal <= 9) {
        colorNumberImage('g', heal).Draw(x + 13, y + 26); // health: bottom left
    }
    else {
        colorNumberImage('g', heal / 10).Draw(x + 9, y + 26); // health: bottom left
        colorNumberImage('g', heal % 10).Draw(x + 13, y + 26); // health: bottom left
    }
    if (cost <= 9) {
        colorNumberImage('b', cost).Draw(x + 13,y - 6); // cost: top left
    }
    else {
        colorNumberImage('b', cost / 10).Draw(x + 9,y - 6); // cost: top left
        colorNumberImage('b', cost % 10).Draw(x + 13,y - 6); // cost: top left
    }
    if (greyout_) greyOutImage().Draw(x,y);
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

int Card::getBudgetCost() const{
    if (isNull_) {
        throw std::logic_error("getBudgetCost called on null card");
    }
    int hits = 1;
    if (suit_ == Suit::Spades) {
        hits = 3; // spades triple hit
    }
    Enhancement costEnh = (enhancement_ == Enhancement::Stone) ? Enhancement::None : enhancement_;
    int discount = baseStats(rank_).cost - costWithEnhancement(costEnh);

    int value = hits * getAttack() * 2 + getStartingHealth() - 2 * discount;
    if (suit_ == Suit::Hearts) value += 2;
    if (suit_ == Suit::Diamonds) value += 2;
    if (value < 1) value = 1;
    return value;
}

void Card::setSelect(bool selected) {
    selected_ = selected;
}

bool Card::getSelect() const{
    return selected_;
}

void Card::setGreyout(bool greyout) {
    greyout_ = greyout;
}