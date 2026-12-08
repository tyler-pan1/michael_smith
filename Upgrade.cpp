#include "Upgrade.h"
#include "Card.h"
#include <stdexcept>
#include "RandomUtil.h"
#include <vector>

namespace {

const int MAX_BONUS = 3;

const int CHAOS_STATS_DOWN_WEIGHT = 3;
const int CHAOS_STATS_NONE_WEIGHT = 5;
const int CHAOS_STATS_UP_WEIGHT = 3;

const int CHAOS_EDITION_NONE_WEIGHT = 20;
const int CHAOS_EDITION_FOIL_WEIGHT = 6;
const int CHAOS_EDITION_HOLOGRAPHIC_WEIGHT = 5;
const int CHAOS_EDITION_POLYCHROME_WEIGHT = 4;

const int CHAOS_REROLL_ENHANCEMENT_PERCENT = 60;
const int CHAOS_REROLL_SUIT_PERCENT = 60;

const int EDITION_FOIL_WEIGHT = 7;
const int EDITION_HOLOGRAPHIC_WEIGHT = 6;
const int EDITION_POLYCHROME_WEIGHT = 3;

const int SUIT_COUNT = 4;
const int ENHANCEMENT_COUNT = 4;


const std::vector<int> CHAOS_STATS_WEIGHTS = {CHAOS_STATS_DOWN_WEIGHT, CHAOS_STATS_NONE_WEIGHT, CHAOS_STATS_UP_WEIGHT};
const std::vector<int> CHAOS_EDITION_WEIGHTS = {CHAOS_EDITION_NONE_WEIGHT, CHAOS_EDITION_FOIL_WEIGHT, CHAOS_EDITION_HOLOGRAPHIC_WEIGHT, CHAOS_EDITION_POLYCHROME_WEIGHT};
const std::vector<int> EDITION_WEIGHTS = {EDITION_FOIL_WEIGHT, EDITION_HOLOGRAPHIC_WEIGHT, EDITION_POLYCHROME_WEIGHT};

// returns -1, 0, or +1
int chaosStatsRoll() {
    return RandomUtil::pickWeightedIndex(CHAOS_STATS_WEIGHTS) - 1;
}

void applyChaos(Card& c) {
    c.setAttackBonus(c.getAttackBonus() + chaosStatsRoll());
    c.setHealthBonus(c.getHealthBonus() + chaosStatsRoll());
    c.setCostBonus(c.getCostBonus() + chaosStatsRoll());
    int roll = chaosStatsRoll();
    c.setRank((c.getRank() - 1 + roll + 13) % 13 + 1);   // wraps A <-> K
    if (RandomUtil::randIntRange(1, 100) <= CHAOS_REROLL_ENHANCEMENT_PERCENT) {
        c.setEnhancement(static_cast<Enhancement>(RandomUtil::randIntRange(0, ENHANCEMENT_COUNT - 1)));
    }
    if (RandomUtil::randIntRange(1, 100) <= CHAOS_REROLL_SUIT_PERCENT) {
        c.setSuit(static_cast<Suit>(RandomUtil::randIntRange(0, SUIT_COUNT - 1)));
    }
    if (c.getEdition() == Edition::None){
        c.setEdition(static_cast<Edition>(RandomUtil::pickWeightedIndex(CHAOS_EDITION_WEIGHTS)));
    }
}

} // namespace end


bool Upgrade::canApply(UpgradeType t, const Card& c) {
    if (c.isNull()) throw std::logic_error("cannot apply upgrade to null card");
    switch (t) {
    case UpgradeType::HealthUp:
        return c.getHealthBonus() < MAX_BONUS;
    case UpgradeType::AttackUp:
        return c.getAttackBonus() < MAX_BONUS;
    case UpgradeType::CostDown:
        return -c.getCostBonus()< MAX_BONUS;
    case UpgradeType::RankUp:
        return true;
    case UpgradeType::RankDown:
        return true;
    case UpgradeType::Chaos:
        return true;
    case UpgradeType::MakeStone:
        return c.getEnhancement() != Enhancement::Stone;
    case UpgradeType::MakeGlass:
        return c.getEnhancement() != Enhancement::Glass;
    case UpgradeType::MakeGold:
        return c.getEnhancement() != Enhancement::Gold;
    case UpgradeType::RandomEdition:
        return c.getEdition() == Edition::None;
    case UpgradeType::Delete:
        return true;
    case UpgradeType::SuitChange:
        return true;
    default:
        throw std::logic_error("unknown upgrade type");
    }
}

void Upgrade::apply(UpgradeType t, Card& c) {
    if (c.isNull()) throw std::logic_error("cannot apply upgrade to null card");
    if (!canApply(t, c)) throw std::logic_error("upgrade cannot be applied to this card");
    switch (t) {
    case UpgradeType::HealthUp:
        c.setHealthBonus(c.getHealthBonus() + 1);
        break;
    case UpgradeType::AttackUp:
        c.setAttackBonus(c.getAttackBonus() + 1);
        break;
    case UpgradeType::CostDown:
        c.setCostBonus(c.getCostBonus() - 1);
        break;
    case UpgradeType::RankUp:
        c.setRank(c.getRank() % 13 + 1);
        break;
    case UpgradeType::RankDown:
        c.setRank((c.getRank() + 11) % 13 + 1);
        break;
    case UpgradeType::Chaos: 
        applyChaos(c);
        break;
    case UpgradeType::MakeStone:
        c.setEnhancement(Enhancement::Stone);
        break;
    case UpgradeType::MakeGlass:
        c.setEnhancement(Enhancement::Glass);
        break;
    case UpgradeType::MakeGold:
        c.setEnhancement(Enhancement::Gold);
        break;
    case UpgradeType::RandomEdition:
        c.setEdition(static_cast<Edition>(1 + RandomUtil::pickWeightedIndex(EDITION_WEIGHTS)));
        break;
    case UpgradeType::Delete:
        throw std::logic_error("Delete is handled by the shop, not apply");
        break;
    case UpgradeType::SuitChange: {
        int current = static_cast<int>(c.getSuit());
        int roll = RandomUtil::randIntRange(0, SUIT_COUNT - 2);
        if (roll >= current) roll++; // skip current suit
        c.setSuit(static_cast<Suit>(roll));
        break;
    }
    default:
        throw std::logic_error("unknown upgrade type");
    }
}