#include "Deck.h"
#include "Card.h"
#include "FEHRandom.h"
#include <stdexcept>
#include <vector>

namespace {

// returns a random int in [min, max]
// requires: min <= max, and max - min < 32768
int randIntRange(int min, int max) {
    return min + Random.RandInt() % (max - min + 1);
}

} // namespace ends

Deck::Deck() {
    for (int i = 1; i <= 13; i++) {
        cards_.push_back(Card(i));
    }
}

Card Deck::drawCard() {
    if (cards_.empty()) {
        throw std::logic_error("cannot draw from empty deck");
    }
    int r = randIntRange(0, size() - 1);

    Card drawn = cards_.at(r);
    cards_.at(r) = cards_.back();
    cards_.pop_back();
    return drawn;
}

void Deck::add(const Card& c) {
    cards_.push_back(c);
}

void Deck::append(const std::vector<Card>& inCards) {
    cards_.insert(inCards.end(), inCards.begin(), inCards.end());
}

bool Deck::isEmpty() const {
    return cards_.empty();
}

int Deck::size() const {
    return static_cast<int>(cards_.size());
}

std::vector<Card> Deck::drawHand(int n) {
    // max handsize is 17 cards
    if (cards_.empty()) {
        throw std::logic_error("cannot draw hand from empty deck");
    }
    std::vector<Card> hand;
    for(int i = 0; i < n && !cards_.empty(); i++) {
        hand.push_back(drawCard());
    }
    return hand;
}
