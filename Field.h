#ifndef FIELD_H
#define FIELD_H

#include "Card.h"

class Field {
    private:
        // Field Cards
        Card playerFieldCards[4];
        Card opponentFieldCards[2][4];
    public:
        // FIELD CARDS
        Field();
        void setPlayerFieldCard(int position, Card card);
        void setOpponentFieldCard(int row, int position, Card card);
        Card getPlayerFieldCard(int position) const;
        Card getOpponentFieldCard(int row, int position) const;
        void renderField();
};

#endif