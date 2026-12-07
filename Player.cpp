#include "Player.h"
#include <stdexcept>

namespace {

// Starting value constants
const int STARTING_STARTING_ENERGY = 4; // 4
const int STARTING_ENERGY_PER_ROUND = 2;
const int STARTING_COINS = 0; // 0
const int STARTING_MATCH_NUMBER = 1;
const int STARTING_HAND_SIZE = 4; // 4


} // namespace ends

Player::Player(): startingEnergy(STARTING_STARTING_ENERGY), energyPerRound(STARTING_ENERGY_PER_ROUND) ,
                coins(STARTING_COINS), matchNumber(STARTING_MATCH_NUMBER), handSize(STARTING_HAND_SIZE){
}

void Player::setStartingEnergy(int energy) {
    if (energy < 0) {
        throw std::logic_error("cannot make starting energy negative");
    }
    startingEnergy = energy;
}
int Player::getStartingEnergy() const {
    return startingEnergy;
}
void Player::setEnergyPerRound(int energy) {
    if (energy < 0) {
        throw std::logic_error("cannot make energy/round negative");
    }
    energyPerRound = energy;
}
int Player::getEnergyPerRound() const {
    return energyPerRound;
}
void Player::setCoins(int coinsIn) {
    if (coins < 0) {
        throw std::logic_error("cannot make coins negative");
    }
    coins = coinsIn;
}
int Player::getCoins() const {
    return coins;
}
void Player::addCoins(int coinsIn) {
    coins += coinsIn;
}
void Player::setMatchNumber(int number) {
    if (number < 1) {
        throw std::logic_error("cannot make match number less than 1");
    }
    matchNumber = number;
}
int Player::getMatchNumber() const{
    return matchNumber;
}
void Player::setHandSize(int size) {
    if (size < 1) {
        throw std::logic_error("cannot make hand size less than 1");
    }
    handSize = size;
}
int Player::getHandSize() const {
    return handSize;
}

Deck& Player::getDeck() {
    return deck;
}

PermanentUpgradePurchases Player::getUpgradePurchaseCount() const {
    PermanentUpgradePurchases p;
    p.baseEnergy = startingEnergy - STARTING_STARTING_ENERGY;
    p.energyPerRound = energyPerRound - STARTING_ENERGY_PER_ROUND;
    p.handSize = handSize - STARTING_HAND_SIZE;
    return p;
}