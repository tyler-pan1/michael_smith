#ifndef FIELD_H
#define FIELD_H

#include "Card.h"
#include <vector>

class Field {
    private:
        // Field Cards
        Card playerFieldCards[4];
        Card opponentFieldCards[2][4];
        static int hitTarget(Card attackers[], Card defenders[], Card behind[], std::vector<Card>& killed, int slot, int t);
    public:
        // FIELD CARDS
        Field();
        void setPlayerFieldCard(int position, Card card);
        void setOpponentFieldCard(int row, int position, Card card);
        Card getPlayerFieldCard(int position) const;
        Card getOpponentFieldCard(int row, int position) const;
        void renderField(bool playerSide = false, int slot = -1, int target = -1) const;
        int runCombat(std::vector<Card>& playerKilled);
        std::vector<Card> clear();
        int diamondCount() const;
        Card sacrifice(int pos);

        int goldCount() const;

        // Step by step for animation
        void advanceQueue();
        void applyMender();
        std::vector<int> targets(bool playerSide, int slot) const;   // slots this card hits
        int playerHit(int slot, int target);
        int enemyHit(int slot, int target, std::vector<Card>& playerKilled);
};

#endif