#include "Field.h"
#include "Card.h"
#include "Player.h"
#include "Gui.h"

#include "FEHImages.h"
#include <algorithm>
#include <stdexcept>
#include <string>

namespace{
    // Player card positions
const int PLAYER_FIELD_COORDINATES[4][2] =
{
    {86, 129},
    {121, 129},
    {155, 129},
    {189, 129},
};

// Opponent front card positions
const int OPPONENT_FIRST_FIELD_COORDINATES[4][2] =
{
    {86, 63},
    {121, 63},
    {155, 63},
    {189, 63},
};

// Opponent back card positions
const int OPPONENT_SECOND_FIELD_COORDINATES[4][2] =
{
    {86, 21},
    {121, 21},
    {155, 21},
    {189, 21},
};

const int DECK_FIELD_COORDS[2] {262, 75};
const int DECK_SIZE_TEXT_START_COORDS[2] {254, 58};
const int DECK_SIZE_TEXT_END_COORDS[2] {285, 58};

void healOne(Card& c) {
    if (!c.isNull() && c.getHealth() < c.getStartingHealth()) {
        c.setHealth(c.getHealth() + 1);
    }
}

} // namespace ends

Field::Field() {
    // slots start empty (Card() is a null card)
}

// Field.cpp
void Field::renderField(bool playerSide, int slot, int target) const {
    for (int i = 0; i < 4; i++) {
        const int moveDist = 6;
        int t = (target == -1) ? slot : target;       // no target: straight ahead
        int playerDy = (playerSide && i == slot) ? -moveDist : 0;   // move up toward enemy
        int enemyDy  = (!playerSide && i == slot) ? moveDist : 0;   // move down toward player
        int playerDx = (playerSide && i == slot) ? (t-slot) * moveDist : 0; // move sideways
        int enemyDx = (!playerSide && i == slot) ? (t-slot) * moveDist : 0; // move sideways

        if (!playerFieldCards[i].isNull()) {
            playerFieldCards[i].draw(PLAYER_FIELD_COORDINATES[i][0] + playerDx,
                                    PLAYER_FIELD_COORDINATES[i][1] + playerDy);
        }
        if (!opponentFieldCards[0][i].isNull()) {
            opponentFieldCards[0][i].draw(OPPONENT_FIRST_FIELD_COORDINATES[i][0] + enemyDx,
                                        OPPONENT_FIRST_FIELD_COORDINATES[i][1] + enemyDy);
        }
        if (!opponentFieldCards[1][i].isNull()) {
            opponentFieldCards[1][i].draw(OPPONENT_SECOND_FIELD_COORDINATES[i][0],
                                        OPPONENT_SECOND_FIELD_COORDINATES[i][1]);
        }
    }
    Gui gui;
    printf(std::to_string(player.getDeck().size()).c_str());;
    gui.writeNumber(player.getDeck().size(), "gui_", DECK_SIZE_TEXT_START_COORDS, DECK_SIZE_TEXT_END_COORDS, 5, 1, 2);
    if (player.getDeck().size() > 0){
        // printf("drawDeck\n");
        FEHImage deckImg;
        deckImg.Open("img/card_back.png");
        deckImg.Draw(DECK_FIELD_COORDS[0], DECK_FIELD_COORDS[1]);
        // printf("drawDeck2\n");
    }
}

void Field::setPlayerFieldCard(int position, Card card)
{
    if (position >= 0 && position < 4) {
        card.setSelect(false);
        playerFieldCards[position] = card;
    }
    else {
        throw std::logic_error("cannot set field card with position: " + std::to_string(position));
    }
}

void Field::setOpponentFieldCard(int row, int position, Card card)
{
    if (row >= 0 && row < 2 &&
        position >= 0 && position < 4) {
        opponentFieldCards[row][position] = card;
    }
    else {
        throw std::logic_error("cannot set field card with position: " + std::to_string(position)
                                + " or with row: " + std::to_string(row));
    }
}

Card Field::getPlayerFieldCard(int position) const
{
    if (position >= 0 && position < 4) {
        return playerFieldCards[position]; 
    }
    else {
        throw std::logic_error("requested field position out of bounds: " + std::to_string(position));
    }
}

Card Field::getOpponentFieldCard(int row, int position) const
{
    if (row >= 0 && row < 2 &&
        position >= 0 && position < 4) {
        return opponentFieldCards[row][position];
    }
    else {
        throw std::logic_error("cannot get field card with position: " + std::to_string(position)
                                + " or with row: " + std::to_string(row));
    }
}

int Field::hitTarget(Card attackers[], Card defenders[], Card behind[], std::vector<Card>& killed, int slot, int t) {
    if (attackers[slot].isNull()) return 0;
    int attack = attackers[slot].getAttack();
    if (attack == 0) return 0;

    if (defenders[t].isNull()) return attack;     // empty slot go onto the scale
        
    int overkill = defenders[t].takeDamage(attack);
    if (defenders[t].getHealth() == 0) {
        killed.push_back(defenders[t]);
        defenders[t] = Card();
    }
    if (overkill > 0 && behind != nullptr && !behind[t].isNull()) {
        behind[t].takeDamage(overkill);
        if (behind[t].getHealth() == 0) {
            killed.push_back(behind[t]);
            behind[t] = Card();
        }
    }
    return 0;
}

void Field::advanceQueue() {
    for (int i = 0; i < 4; i++) {
        if (!opponentFieldCards[1][i].isNull() && opponentFieldCards[0][i].isNull()) {
            opponentFieldCards[0][i] = opponentFieldCards[1][i];
            opponentFieldCards[1][i] = Card();
        }
    }
}
void Field::applyMender() {
    for (int i = 0; i < 4; i++) {
        if (playerFieldCards[i].isNull() || playerFieldCards[i].getSuit() != Suit::Hearts) continue;
        if (i > 0) healOne(playerFieldCards[i - 1]);
        if (i < 3) healOne(playerFieldCards[i + 1]);
    }

    for (int i = 0; i < 4; i++) {
        if (opponentFieldCards[0][i].isNull() || opponentFieldCards[0][i].getSuit() != Suit::Hearts) continue;
        if (i > 0) healOne(opponentFieldCards[0][i - 1]);
        if (i < 3) healOne(opponentFieldCards[0][i + 1]);
    }
}

std::vector<int> Field::targets(bool playerSide, int slot) const {
    const Card& c = playerSide ? playerFieldCards[slot] : opponentFieldCards[0][slot];
    std::vector<int> result;
    if (c.isNull() || c.getAttack() == 0) return result;   // no hits

    if (c.getSuit() == Suit::Spades) {
        for (int t = std::max(0, slot - 1); t <= std::min(3, slot + 1); t++) {
            result.push_back(t);
        }
    } else {
        result.push_back(slot);
    }
    return result;
}

int Field::playerHit(int slot, int target) {
    std::vector<Card> enemyKilled;
    return hitTarget(playerFieldCards, opponentFieldCards[0], opponentFieldCards[1],
                     enemyKilled, slot, target);
}

int Field::enemyHit(int slot, int target, std::vector<Card>& playerKilled) {
    return hitTarget(opponentFieldCards[0], playerFieldCards, nullptr,
                     playerKilled, slot, target);
}

int Field::runCombat(std::vector<Card>& playerKilled) {
    int scale = 0;
    for (int i = 0; i < 4; i++) {
        for (int t : targets(true, i)) 
            scale += playerHit(i, t);
    }
    advanceQueue();
    for (int i = 0; i < 4; i++) {
        for (int t : targets(false, i)) 
            scale -= enemyHit(i, t, playerKilled);
    }
    applyMender();
    return scale;
}


std::vector<Card> Field::clear() {
    std::vector<Card> playerCards;
    for (int i = 0; i < 4; i++) {
        if (!playerFieldCards[i].isNull()) {
            playerCards.push_back(playerFieldCards[i]);
        }
        playerFieldCards[i] = Card();
        opponentFieldCards[0][i] = Card();
        opponentFieldCards[1][i] = Card();
    }
    return playerCards;
}

int Field::diamondCount() const{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (!playerFieldCards[i].isNull() && playerFieldCards[i].getSuit() == Suit::Diamonds) count++;
    }
    return count;
}

int Field::goldCount() const {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (!playerFieldCards[i].isNull() && playerFieldCards[i].getEnhancement() == Enhancement::Gold) count++;
    }
    return count;
}

Card Field::sacrifice(int pos) {
    if (pos < 0 || pos >= 4 || playerFieldCards[pos].isNull()) {
        throw std::logic_error("cannot sacrifice from position: " + std::to_string(pos));
    }
    Card c = playerFieldCards[pos];
    playerFieldCards[pos] = Card();
    return c;
}