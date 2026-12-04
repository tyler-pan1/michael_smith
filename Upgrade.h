#ifndef UPGRADE_H
#define UPGRADE_H

#include "Card.h"

enum class UpgradeType {
    HealthUp, AttackUp, CostDown,
    RankUp, RankDown, Chaos,
    MakeStone, MakeGlass, MakeGold, RandomEdition,
    Delete
};

namespace Upgrade {
    bool canApply (UpgradeType t , const Card& c);
    void apply(UpgradeType t, Card& c);
} // namespace Upgrade


#endif