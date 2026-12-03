#include "Player.h"
#include <stdexcept>

namespace {

const int STARTING_STARTING_ENERGY = 4;
const int STARTING_ENERGY_PER_ROUND = 2;
const int STARTING_CHIPS = 0;
const int STARTING_MATCH_NUMBER = 1;
const int STARTING_HAND_SIZE = 4;


} // namespace ends

Player::Player(): startingEnergy(STARTING_STARTING_ENERGY), energyPerRound(STARTING_ENERGY_PER_ROUND) ,
                chips(STARTING_CHIPS), matchNumber(STARTING_MATCH_NUMBER), handSize(STARTING_HAND_SIZE){}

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
void Player::setChips(int chipsIn) {
    if (chips < 0) {
        throw std::logic_error("cannot make chips negative");
    }
    chips = chipsIn;
}
int Player::getChips() const {
    return chips;
}
void Player::addChips(int chipsIn) {
    chips += chipsIn;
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