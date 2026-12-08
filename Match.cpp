#include "Match.h"
#include "Card.h"
#include "Deck.h"
#include "gui.h"

#include "FEHLCD.h"
#include "FEHUtility.h" 
#include <FEHImages.h>

#include <string>

namespace {
// animation constants
const int TOTAL_DAMAGE = 20;
const float ATTACK_PAUSE = 0.4f;
const float SPADES_ATTACK_PAUSE = 0.2f;
const float SPADES_TIME_BETWEEN_ATTACKS = 0.1f;

// reward constants
const int BASE_REWARD = 5;
const int CHALLENGE_REWARD = 4;
const int HOARDER_MAX_CARDS = 5;
const int SPEEDRUN_MAX_ROUNDS = 5;
const int COINS_PER_GOLD = 3;

// coordinates
const int ENERGY_COORDINATES[2] = 
{
    64,
    182,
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

const int FIRST_CARD_IN_HAND_COORDINATES[2] = {8, 203};

const int ROUND_NUMBER_TEXT_START_COORDS[2] {249, 126};
const int ROUND_NUMBER_TEXT_END_COORDS[2] {290, 126};

// Because I am dumb, I added a 2 pixel separator at the "balanced", I'm just going to hard-code the position values of all "health" rectangles.
const int HEALTH_COORDINATES[20][2] =
{
    // Above
    {20, 26},
    {20, 32},
    {20, 38},
    {20, 44},
    {20, 50},
    {20, 56},
    {20, 62},
    {20, 68},
    {20, 74},
    {20, 80},
    
    // Below
    {20, 89},
    {20, 95},
    {20, 101},
    {20, 107},
    {20, 113},
    {20, 119},
    {20, 125},
    {20, 131},
    {20, 137},
    {20, 143},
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
    Gui gui;
    gui.writeNumber(getEnergy(), "energy_", ENERGY_COORDINATES, ENERGY_COORDINATES, 6, 1, 0);

    // LCD.SetFontColor(0x009AFA);
    // LCD.SetFontScale(0.5);
    // LCD.WriteAt(getEnergy(), ENERGY_COORDINATES[0], ENERGY_COORDINATES[1]);
}

void Match::renderHealth() const {
    int damageDiff = damageDifference;
    // clip/clamp the damage to [-10, 10]
    if (abs(damageDiff) > 10){
        // get the sign, then mult by 10 (max health)
        damageDiff = (abs(damageDiff)/damageDiff) * 10;
    }
    
    // 10 is at the halfway point.
    // because 10 is the halfway, we can, for the enemy damage, just iterate from top-down and generate the damage-markers
    // These damage_markers will be red.
    for (int i=0; i < (10-damageDiff); i++)
    {
        // rectangle width: 19
        // rectangle height: 3
        // predefined red color
        LCD.SetFontColor(0xED1C24);
        LCD.DrawRectangle(HEALTH_COORDINATES[i][0], HEALTH_COORDINATES[i][1], 30, 5);
        LCD.FillRectangle(HEALTH_COORDINATES[i][0], HEALTH_COORDINATES[i][1], 30, 5);
    }

    // Now go from bottom-up with green for YOUR HP
    // Thes'll be green
    for (int i=20; i > (10-damageDiff); i--)
    {
        // rectangle width: 29
        // rectangle height: 4
        // predefined green color
        LCD.SetFontColor(0x22B14C);
        LCD.DrawRectangle(HEALTH_COORDINATES[i-1][0], HEALTH_COORDINATES[i-1][1], 30, 5);
        LCD.FillRectangle(HEALTH_COORDINATES[i-1][0], HEALTH_COORDINATES[i-1][1], 30, 5);
    }
}

void Match::renderHand() const {
    for (int i = 0; i < hand.size(); i++) {
        hand.at(i).draw(FIRST_CARD_IN_HAND_COORDINATES[0] + 18*i, FIRST_CARD_IN_HAND_COORDINATES[1]);
    }
}

void Match::renderRoundNumber() const {
    Gui gui;
    gui.writeNumber(Match::getRoundNumber(), "gui_", ROUND_NUMBER_TEXT_START_COORDS, ROUND_NUMBER_TEXT_END_COORDS, 5, 1, 2);
}

void Match::animateFrame(const Field& field, bool playerSide, int slot, int target) const {
    render();
    field.renderField(playerSide, slot, target);   // field on top of background
    Card c;
    if (slot != -1) c = playerSide ? field.getPlayerFieldCard(slot) : field.getOpponentFieldCard(0, slot);
    LCD.Update();
    if (!c.isNull() && c.getSuit() == Suit::Spades) {
        Sleep(SPADES_ATTACK_PAUSE);
        render();
        field.renderField();
        LCD.Update();
        Sleep(SPADES_TIME_BETWEEN_ATTACKS);
    }
    else {
        Sleep(ATTACK_PAUSE);
    }
}

// CONSTRUCTOR
Match::Match(int energy) : roundNumber(1), damageDifference(0), energy(energy), cardsPlayed(0), sacrifices(0), cardsLost(0), damDealt(0), damTaken(0) {
    // set to 10 so that damage meter is full and balanced at the start.
    backgroundPath = "img/menu_field.png";
}

// GAME INFORMATION
void Match::setRoundNumber(int round) {
    if (round >= 1) roundNumber = round;

    else {
        throw std::logic_error("invalid round number: " + std::to_string(round));
    }
}

int Match::getRoundNumber() const {
    return roundNumber;
}

// HEALTH
int Match::getDamageDifference() const{
    return damageDifference;
}

void Match::addDamage(int damage) {
    damageDifference += damage;
}

// ENERGY
void Match::setEnergy(int amount) {
    if (amount >= 0) energy = amount;
}

int Match::getEnergy() const {
    return energy;
}

// Combat
void Match::runCombat(Field& field, std::vector<Card>& playerKilled) {
    for (int i = 0; i < 4; i++) {
        std::vector<int> hits = field.targets(true, i);
        for (int t : hits) {
            int damage = field.playerHit(i, t);
            addDamage(damage);
            damDealt += damage;
            animateFrame(field, true, i, t);
        }
    }
    field.advanceQueue();
    animateFrame(field, true, -1, -1);

    for (int i = 0; i < 4; i++) {
        std::vector<int> hits = field.targets(false, i);
        for (int t : hits) {
            int damage = field.enemyHit(i, t, playerKilled);
            addDamage(-damage);
            damTaken += damage;
            animateFrame(field, false, i, t);
        }
    }
    field.applyMender();
    animateFrame(field, true, -1, -1);
}

void Match::render() const {
    // Render background.
    renderBackground(backgroundPath);

    // Render energy.
    renderEnergy();

    // Render health.
    renderHealth();

    renderHand();

    // render roundnumber
    renderRoundNumber();
}

void Match::appendHand(const std::vector<Card>& inCards) {
    hand.insert(hand.end(), inCards.begin(), inCards.end());
}

std::vector<Card> Match::getHand() const {
    return hand;
}

void Match::setHand(const std::vector<Card>& inCards) {
    hand = inCards;
}

void Match::highlightCard(int index) {
    hand.at(index).setSelect(true);
}

void Match::unhighlightHand() {
    for (int i = 0; i < static_cast<int>(hand.size()); i++) {
        hand.at(i).setSelect(false);
    }
}

Card Match::popCard(int cardIndex) {
    if (hand.size() > cardIndex){
        Card cardAtIndex = hand.at(cardIndex);
        hand.erase(hand.begin() + cardIndex);
        return cardAtIndex;
    } else {
        throw std::logic_error("index out of bounds: " + std::to_string(cardIndex));
    }
}

WinLoseState Match::getWinLoseState() const {
    if (damageDifference >= 10) return WinLoseState::Win;
    else if (damageDifference <= -10) return WinLoseState::Lose;
    return WinLoseState::None;
}

int Match::calculateReward(int goldCount)  {
    pob = {0,0,0,0,0,0,0,0};
    int amount = BASE_REWARD;
    pob.base = BASE_REWARD;
    amount += damageDifference - 10;
    pob.overkill = damageDifference - 10;
    amount += goldCount * COINS_PER_GOLD;
    pob.gold = goldCount * COINS_PER_GOLD;
    if (cardsPlayed <= HOARDER_MAX_CARDS) {amount += CHALLENGE_REWARD; pob.hoarder = CHALLENGE_REWARD;}
    if (roundNumber <= SPEEDRUN_MAX_ROUNDS) {amount += CHALLENGE_REWARD; pob.speedrunner = CHALLENGE_REWARD;}
    if (sacrifices == 0) {amount += CHALLENGE_REWARD; pob.pacifist = CHALLENGE_REWARD;}
    if (cardsLost == 0) {amount += CHALLENGE_REWARD; pob.perfectionist = CHALLENGE_REWARD;}
    pob.total = amount;
    return amount;
}

void Match::incrementCardsPlayed() {cardsPlayed++;}
void Match::incrementSacrifice() {sacrifices++;}
void Match::addCardsLost(int count) {cardsLost+=count;}

int Match::getCardsPlayed() const {return cardsPlayed;}
int Match::getSacrifices() const {return sacrifices;}
int Match::getDamDealt() const {return damDealt;}
int Match::getDamTaken() const {return damTaken;}

PayoutBreakdown Match::getPayoutBreakdown() const{return pob;}