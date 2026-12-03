#ifndef RANDCARDGEN_H
#define RANDCARDGEN_H

#include "Card.h"

class RandCardGen {
    public:
        RandCardGen();
        const Card& generateCard(int value) const;
    private:
        int modifierFactor;
};

#endif