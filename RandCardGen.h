#ifndef RANDCARDGEN_H
#define RANDCARDGEN_H

#include "Card.h"
#include <vector>

class RandCardGen {
    public:
        RandCardGen(float modifierFactor = 1.0);
        Card generateCard(int min, int max) const;
        void setModifierFactor(float factor);
        float getModifierFactor() const;
        void addModifierFactor(float factor);
    private:
        float modifierFactor_;
        std::vector<int> suitWeights_;
        std::vector<int> enhancementWeights_;
        std::vector<int> editionWeights_;
        void updateWeights();
        std::vector<int> fittingRanks(Suit s, Enhancement en, Edition ed, int min, int max) const;
};

#endif