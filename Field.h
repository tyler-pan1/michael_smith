#ifndef FIELD_H
#define FIELD_H

#include "Card.h"
#include <vector>

class Field {
    private:
        // Field Cards
        Card playerFieldCards[4];
        Card opponentFieldCards[2][4];
        static int attackRow(Card attackers[], Card defenders[], Card behind[], std::vector<Card>& killed);
    public:
        // FIELD CARDS
        Field();
        void setPlayerFieldCard(int position, Card card);
        void setOpponentFieldCard(int row, int position, Card card);
        Card getPlayerFieldCard(int position) const;
        Card getOpponentFieldCard(int row, int position) const;
        void renderField() const;
        int runCombat(std::vector<Card>& playerKilled);
        std::vector<Card> clear();
        int diamondCount() const;
        Card sacrifice(int pos);
};

#endif