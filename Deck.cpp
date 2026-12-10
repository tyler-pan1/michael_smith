#include "Deck.h"
#include "Card.h"
#include "RandomUtil.h"
#include <stdexcept>
#include <vector>
#include "math.h"
#include <string>

Deck::Deck() {
    for (int i = 1; i <= 13; i++) {
        cards_.push_back(Card(i));
    }
}

Card Deck::drawCard() {
    if (cards_.empty()) {
        throw std::logic_error("cannot draw from empty deck");
    }
    int r = RandomUtil::randIntRange(0, cards_.size() - 1);

    Card drawn = cards_.at(r);
    cards_.at(r) = cards_.back();
    cards_.pop_back();
    return drawn;
}

void Deck::add(const Card& c) {
    cards_.push_back(c);
}

void Deck::append(const std::vector<Card>& inCards) {
    cards_.insert(cards_.end(), inCards.begin(), inCards.end());
}

bool Deck::isEmpty() const {
    return cards_.empty();
}

int Deck::size() const {
    return static_cast<int>(cards_.size());
}

std::vector<Card> Deck::drawHand(int n) {
    // max handsize is 17 cards
    std::vector<Card> hand = {};
    for(int i = 0; i < n && !cards_.empty(); i++) {
        hand.push_back(drawCard());
    }
    return hand;
}

void Deck::printDeck(){
    int maxCardsInLine = 19;
    for (int i = 0; i< static_cast<int>(cards_.size()); i++) {
        // because int division, I SHOULDN'T need floor, but just to be safe
        // add +1 so no divide by 0
        int layer = std::floor((i+1)/(maxCardsInLine+1));
        Card card = cards_.at(i);
        card.draw(16*(i%maxCardsInLine), (25*layer));
    }
}