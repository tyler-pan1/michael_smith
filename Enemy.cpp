#include "Enemy.h"
#include <vector>
#include "Field.h"
#include "Card.h"
#include "RandCardGen.h"
#include "RandomUtil.h"

namespace {
    const int BASE_STARTING_BUDGET = 10;
    const int BASE_BUDGET_PER_ROUND = 6;
    const int STARTING_BUDGET_GROWTH_PER_MATCH = 1;
    const float BUDGET_PER_ROUND_GROWTH_PER_MATCH = 0.67f;
    const float MODIFIER_FACTOR_PER_MATCH = 0.15f;
}

Enemy::Enemy(int matchNumber) : matchNumber_(matchNumber), generator_(1 + (matchNumber_ - 1) * MODIFIER_FACTOR_PER_MATCH, true){
    budget_ = BASE_STARTING_BUDGET + STARTING_BUDGET_GROWTH_PER_MATCH * (matchNumber_ - 1);
    budgetPerRound_ = BASE_BUDGET_PER_ROUND + (matchNumber_ - 1)*BUDGET_PER_ROUND_GROWTH_PER_MATCH + 0.0001f;
}

void Enemy::placeStartingCards(Field& field) {
    std::vector<int> emptySlots = {0, 1, 2, 3};

    while (!emptySlots.empty()) {
        int share = budget_ / static_cast<int>(emptySlots.size());
        Card c = generator_.generateCard(share / 2, budget_);
        if (c.isNull()) break;

        int pick = RandomUtil::randIntRange(0, static_cast<int>(emptySlots.size()) - 1);
        field.setOpponentFieldCard(0, emptySlots.at(pick), c);
        budget_ -= c.getBudgetCost();
        emptySlots.erase(emptySlots.begin() + pick);
    }
}

void Enemy::placeQueueCards(Field& field) {
    std::vector<int> emptySlots;
    for (int i = 0; i < 4; i++) {
        if (field.getOpponentFieldCard(1, i).isNull()) emptySlots.push_back(i);
    }
    budget_ += budgetPerRound_;

    while (!emptySlots.empty()) {
        int share = budget_ / static_cast<int>(emptySlots.size());
        Card c = generator_.generateCard(share / 2, budget_);
        if (c.isNull()) break;

        int pick = RandomUtil::randIntRange(0, static_cast<int>(emptySlots.size()) - 1);
        field.setOpponentFieldCard(1, emptySlots.at(pick), c);
        budget_ -= c.getBudgetCost();
        emptySlots.erase(emptySlots.begin() + pick);
    }
}

