#ifndef ENEMY_H
#define ENEMY_H

#include "Field.h"
#include "RandCardGen.h"

class Enemy {
    public:
        Enemy(int matchNumber);
        void placeStartingCards(Field& Field);
        void placeQueueCards(Field& Field);
    private:
        int matchNumber_;
        int budget_;
        int budgetPerRound_;
        RandCardGen generator_;
};
#endif
