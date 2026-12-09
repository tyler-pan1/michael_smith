#include "Enemy.h"
#include <vector>
#include <algorithm>
#include "Field.h"
#include "Card.h"
#include "RandCardGen.h"
#include "RandomUtil.h"

namespace {
    const int BASE_STARTING_BUDGET = 11;
    const int BASE_BUDGET_PER_ROUND = 6;
    const float STARTING_BUDGET_GROWTH_PER_MATCH = 1.5f;
    const float BUDGET_PER_ROUND_GROWTH_PER_MATCH = 0.67f;
    const float MODIFIER_FACTOR_PER_MATCH = 0.15f;
    const int BASE_MIN_CARD_VALUE = 5;               // plain 2 of Clubs
    const float MIN_CARD_VALUE_GROWTH_PER_MATCH = 0.67f;

/*
Created this function cuz the enemy is too stupid, so I wanted to give it some rhyme
to its reasoning instead of plain random.
Parameters:
    field: used to get current field state
    c: card being used to grade the slot
    row: 0 for starting row, 1 for queue row
    slot: [0,3] index in row being checked
*/
int scoreSlot(const Field& field, const Card& c, int row, int slot) {
    int grade = RandomUtil::randIntRange(0,2); // little bit of random
    Suit suit = c.getSuit();
    Card across = field.getPlayerFieldCard(slot);
    Card front = field.getOpponentFieldCard(0, slot);
    // encourage spades in the middle slots
    if (suit == Suit::Spades && (slot == 1 || slot == 2)) {
        grade += 2;
    }
    // encourage hearts in middle slots but less
    else if (suit == Suit::Hearts && (slot == 1 || slot == 2)) {
        grade += 1;
    }
    // discourage other cards in those slots to keep them open for these suits
    else if (slot == 1 || slot == 2) {
        grade--;
    }
    // back row only
    if (row == 1) {
        // punish placement if row in front is occupied, reward empty row in front
        if (front.isNull()){
            grade += 3;
            // check if card will force a response
            if (across.isNull()) {
                // check card "pressure" if card is damage dealing
                grade += std::min(c.getAttack(), 3); // essentially limit to 3 max
            }
        }
        else {
            grade--;
        }
        // promote blocking big hitters
        if (front.isNull() && !across.isNull()) {
            grade += std::min(across.getAttack(), 4);
        }

        // will arrive next round and kill the player card across on arrival
        if (front.isNull() && !across.isNull() && c.getAttack() >= across.getHealth()) {
            grade += 3;
            if (across.getEnhancement() == Enhancement::Glass) grade += 1;   // lost for the run, extra pressure on the player
        }
        // check if block player for more than one turn 
        if (!across.isNull() && across.getAttack() < c.getHealth()) {
            grade += 3;
        }
    }
    return grade;
}

} // namespace end

Enemy::Enemy(int matchNumber) : matchNumber_(matchNumber), generator_(1 + (matchNumber_ - 1) * MODIFIER_FACTOR_PER_MATCH, true){
    budget_ = BASE_STARTING_BUDGET + STARTING_BUDGET_GROWTH_PER_MATCH * static_cast<int>((matchNumber_ - 1) + 0.001f);
    budgetPerRound_ = BASE_BUDGET_PER_ROUND + static_cast<int>((matchNumber_ - 1)*BUDGET_PER_ROUND_GROWTH_PER_MATCH + 0.001f);
    minCardValue_ = BASE_MIN_CARD_VALUE + static_cast<int>((matchNumber_ - 1) * MIN_CARD_VALUE_GROWTH_PER_MATCH + 0.001f);
}

void Enemy::placeStartingCards(Field& field) {
    std::vector<int> emptySlots = {0, 1, 2, 3};

    while (!emptySlots.empty()) {
        int share = budget_ / static_cast<int>(emptySlots.size());
        Card c = generator_.generateCard(share / 2, budget_);
        if (c.isNull()) break;

        // pick the highest-scoring empty slot (row 0 = front row)
        int pick = 0;
        int best = scoreSlot(field, c, 0, emptySlots.at(0));
        for (int k = 1; k < static_cast<int>(emptySlots.size()); k++) {
            int s = scoreSlot(field, c, 0, emptySlots.at(k));
            if (s > best) {
                best = s;
                pick = k;
            }
        }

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

    while (!emptySlots.empty() && budget_ >= minCardValue_) {
        int share = budget_ / static_cast<int>(emptySlots.size());
        int minValue = std::max(minCardValue_ + RandomUtil::randIntRange(0, 4) - 2, share / 2); // add some randomness
        minValue = std::min(minValue, budget_ - 1);
        Card c = generator_.generateCard(minValue, budget_);
        if (c.isNull() || c.getBudgetCost() < minCardValue_ - 2) break;

        // pick the highest-scoring empty slot (row 1 = queue)
        int pick = 0;
        int best = scoreSlot(field, c, 1, emptySlots.at(0));
        for (int k = 1; k < static_cast<int>(emptySlots.size()); k++) {
            int s = scoreSlot(field, c, 1, emptySlots.at(k));
            if (s > best) {
                best = s;
                pick = k;
            }
        }

        field.setOpponentFieldCard(1, emptySlots.at(pick), c);
        budget_ -= c.getBudgetCost();
        emptySlots.erase(emptySlots.begin() + pick);
    }
}