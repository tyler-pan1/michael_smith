#include "RandCardGen.h"
#include "RandomUtil.h"
#include "Card.h"
#include <vector>
#include <stdexcept>

namespace {
    const int CLUBS = 1500;
    const int HEARTS = 100;
    const int DIAMONDS = 100;
    const int SPADES = 100;

    const int ENHANCEMENT_NONE = 1600;
    const int STONE = 100;
    const int GLASS = 100;
    const int GOLD = 100;

    const int EDITION_NONE = 3000;
    const int FOIL = 120;
    const int HOLOGRAPHIC = 80;
    const int POLYCHROME = 50;
}

RandCardGen::RandCardGen(float modifierFactor, bool forEnemy): modifierFactor_(modifierFactor), forEnemy_(forEnemy) {
    if (modifierFactor < 0) throw std::logic_error("cannot instantiate RandCardGen with negative modifierFactor");
    updateWeights();
}

std::vector<int> RandCardGen::fittingRanks(Suit s, Enhancement en, Edition ed, int min, int max) const {
    std::vector<int> acceptableList;    
    for (int j = 1; j <= 13; j++) {
        Card c = Card(j, s, en, ed);
        int budgetCost = c.getBudgetCost();
        if (budgetCost <= max && budgetCost >= min) {
            acceptableList.push_back(j);
        }
    }
    return acceptableList;
}

Card RandCardGen::generateCard(int min, int max) const {
    if (max < 0) throw std::logic_error("cannot form card with budget < 0");
    if (max < min) throw std::logic_error("cannot generate card: min > max");
    if (max == 0) return Card();
    std::vector<int> acceptableList;
    Suit s = Suit::Clubs;
    Enhancement en = Enhancement::None;
    Edition ed = Edition::None;
    // reroll modifiers, try again, max 2 times (runs 3 times total)
    for (int i = 0; i < 3  && acceptableList.empty(); i++) {
        int index = RandomUtil::pickWeightedIndex(suitWeights_);
        s = static_cast<Suit>(index);
        index = RandomUtil::pickWeightedIndex(enhancementWeights_);
        en = static_cast<Enhancement>(index);
        index = RandomUtil::pickWeightedIndex(editionWeights_);
        ed = static_cast<Edition>(index);
        acceptableList = fittingRanks(s, en, ed, min, max);
    }
    // if empty, default clubs, none none
    if (acceptableList.empty()) {
        s = Suit::Clubs;
        en = Enhancement::None;
        ed = Edition::None;
        acceptableList = fittingRanks(s, en, ed, min, max);
    }
    // if still empty, try with min = 1
    if (acceptableList.empty()) {
        acceptableList = fittingRanks(s, en, ed, 1, max);
    }
    // if still empty, give up, return null card
    if (acceptableList.empty()) {
        return Card();
    }
    int roll = RandomUtil::randIntRange(0, static_cast<int>(acceptableList.size()) - 1);
    return Card(acceptableList.at(roll), s, en, ed);
}

void RandCardGen::setModifierFactor(float factor) {
    if (factor < 0) throw std::logic_error("cannot set modifier factor < 0");

    modifierFactor_ = factor;
    updateWeights();
}

float RandCardGen::getModifierFactor() const{
    return modifierFactor_;
}

void RandCardGen::addModifierFactor(float factor) {
    if (modifierFactor_ + factor < 0) throw std::logic_error("cannot set modifier factor < 0");

    modifierFactor_ += factor;
    updateWeights();
}

void RandCardGen::updateWeights() {
    int stone = forEnemy_ ? 0 : static_cast<int>(STONE * modifierFactor_);
    suitWeights_ = {CLUBS, static_cast<int>(HEARTS * modifierFactor_), static_cast<int>(DIAMONDS * modifierFactor_), static_cast<int>(SPADES * modifierFactor_)};
    enhancementWeights_ = {ENHANCEMENT_NONE, static_cast<int>(stone * modifierFactor_), static_cast<int>(GLASS * modifierFactor_), static_cast<int>(GOLD * modifierFactor_)};
    editionWeights_ = {EDITION_NONE, static_cast<int>(FOIL * modifierFactor_), static_cast<int>(HOLOGRAPHIC * modifierFactor_), static_cast<int>(POLYCHROME * modifierFactor_)};
}