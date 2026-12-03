#ifndef ENEMY_H
#define ENEMY_H

#include "Field.h"

class Enemy {
    public:
        Enemy(int matchNumber);
        void PlaceStartingCards(Field& Field);
        void PlaceQueueCards(Field& Field);
    private:
        int matchGrowthFactor;
        int roundGrowthFactor;
        int baseBudget;
};
#endif
