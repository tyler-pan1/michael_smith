#include "Match.h"
#include "Card.h"
#include "Deck.h"

#include "FEHLCD.h"
#include <FEHImages.h>
#include <string>

namespace {

const int ENERGY_COORDINATES[2] = 
{
    155,
    178,
};


const int DECK_COORDINATES[2] = 
{
    277,
    80,
};

const int DECK_COUNT_COORDINATES[2] =
{
    282,
    55,
};

const int FIRST_CARD_IN_HAND_COORDINATES[2] = {10, 200};

// Because I am dumb, I added a 2 pixel separator at the "balanced", I'm just going to hard-code the position values of all "health" rectangles.
const int HEALTH_COORDINATES[20][2] =
{
    // Above
    {71, 71},
    {71, 75},
    {71, 79},
    {71, 83},
    {71, 87},
    {71, 91},
    {71, 95},
    {71, 99},
    {71, 103},
    {71, 107},
    
    // Below
    {71, 112},
    {71, 116},
    {71, 120},
    {71, 124},
    {71, 128},
    {71, 132},
    {71, 136},
    {71, 140},
    {71, 144},
    {71, 148},
};

} // namespace ends


// RENDERING
void Match::renderBackground(std::string file_path) const{
    FEHImage field;
    field.Open(file_path.c_str());
    field.Draw(0, 0);
    field.Close();
}

void Match::renderEnergy() const {
    // hard-code the hex color and scale of the rich-blue of energy
    LCD.SetFontColor(0x009AFA);
    LCD.SetFontScale(0.5);
    LCD.WriteAt(getEnergy(), ENERGY_COORDINATES[0], ENERGY_COORDINATES[1]);
}

// TODO: Figure out some way to render the deck... Or at least deck-count. Unsure if that's going to be part of field or Deck
// void Match::render_deck()
// {
    
//     // get size of deck and deck of total_size
//     const char* deckstring = (to_string(cards_remaining_in_deck) + "/" + to_string(deck_size)).c_str();
//     LCD.SetFontColor(0x3C4468);
//     LCD.WriteAt(deckstring, 282-(strlen(deckstring)*2), 55);
//     if (cards_remaining_in_deck > 0){
//            // draw card-back        
//     }
// }


void Match::renderHealth() const {
    int net_damage = getPlayerDamage() - getOpponentDamage();
    // clip/clamp the damage to [-10, 10]
    if (abs(net_damage) > 10){
        // get the sign, then mult by 10 (max health)
        net_damage = (abs(net_damage)/net_damage) * 10;
    }
    
    // 10 is at the halfway point.
    // because 10 is the halfway, we can, for the enemy damage, just iterate from top-down and generate the damage-markers
    // These damage_markers will be red.
    for (int i=0; i < (10-net_damage); i++)
    {
        // rectangle width: 19
        // rectangle height: 3
        // predefined red color
        LCD.SetFontColor(0xED1C24);
        LCD.DrawRectangle(HEALTH_COORDINATES[i][0], HEALTH_COORDINATES[i][1], 19, 3);
        LCD.FillRectangle(HEALTH_COORDINATES[i][0], HEALTH_COORDINATES[i][1], 19, 3);
    }

    // Now go from bottom-up with green for YOUR HP
    // Thes'll be green
    for (int i=20; i > (10-net_damage); i--)
    {
        // rectangle width: 19
        // rectangle height: 3
        // predefined green color
        LCD.SetFontColor(0x22B14C);
        LCD.DrawRectangle(HEALTH_COORDINATES[i-1][0], HEALTH_COORDINATES[i-1][1], 19, 3);
        LCD.FillRectangle(HEALTH_COORDINATES[i-1][0], HEALTH_COORDINATES[i-1][1], 19, 3);
    }
}

void Match::renderHand() const {
    for (int i = 0; i < hand.size(); i++) {
        hand.at(i).draw(FIRST_CARD_IN_HAND_COORDINATES[0] + 18*i, FIRST_CARD_IN_HAND_COORDINATES[1]);
    }
}

// CONSTRUCTOR
Match::Match()
{
    roundNumber = 1;

    // set to 10 so that damage meter is full and balanced at the start.
    playerDamage = 10;
    opponentDamage = 10;

    energy = 0;

    backgroundPath = "img/menu_field.png";
}

// GAME INFORMATION
void Match::setRoundNumber(int round)
{
    if (round >= 1)
    {
        roundNumber = round;
    }
    else {
        throw std::logic_error("invalid round number: " + std::to_string(round));
    }
}

int Match::getRoundNumber() const
{
    return roundNumber;
}

// HEALTH
void Match::setPlayerDamage(int damage)
{
    if (damage >= 0)
    {
        playerDamage = damage;
    }
}

void Match::setOpponentDamage(int damage)
{
    if (damage >= 0)
    {
        opponentDamage = damage;
    }
}

int Match::getPlayerDamage() const
{
    return playerDamage;
}

int Match::getOpponentDamage() const
{
    return opponentDamage;
}

// ENERGY
void Match::setEnergy(int amount)
{
    if (amount >= 0)
    {
        energy = amount;
    }
}

int Match::getEnergy() const
{
    return energy;
}


void Match::render() const {
    // Render background.
    renderBackground(backgroundPath);

    // Render energy.
    renderEnergy();

    // Render health.
    renderHealth();

    renderHand();
}

void Match::appendHand(const std::vector<Card>& inCards) {
    hand.insert(inCards.end(), inCards.begin(), inCards.end());
}

std::vector<Card> Match::getHand() const {
    return hand;
}

void Match::setHand(const std::vector<Card>& inCards) {
    hand = inCards;
}
