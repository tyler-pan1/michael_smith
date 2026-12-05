#include "Field.h"
#include "Card.h"
#include "Match.h"
#include <stdexcept>
#include <string>
#include <algorithm>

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

void healOne(Card& c) {
    if (!c.isNull() && c.getHealth() < c.getStartingHealth()) {
        c.setHealth(c.getHealth() + 1);
    }
}

} // namespace ends

Field::Field() {
    // slots start empty (Card() is a null card)
}

void Field::renderField() const
{
    // Render the cards in the 4 slots for each player
    for (int i = 0; i < 4; i++)
    {
        // Draw player's cards
        if (!playerFieldCards[i].isNull()){
            playerFieldCards[i].draw(PLAYER_FIELD_COORDINATES[i][0], PLAYER_FIELD_COORDINATES[i][1]);
        }

        // Draw opponent's frontline cards
        if (!opponentFieldCards[0][i].isNull()){
            opponentFieldCards[0][i].draw(OPPONENT_FIRST_FIELD_COORDINATES[i][0], OPPONENT_FIRST_FIELD_COORDINATES[i][1]);
        }
        
        // Draw opponent's backline cards
        if (!opponentFieldCards[1][i].isNull()){
            opponentFieldCards[1][i].draw(OPPONENT_SECOND_FIELD_COORDINATES[i][0], OPPONENT_SECOND_FIELD_COORDINATES[i][1]);
        }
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

// Returns the damage that went onto the scale. Overkill hits the card
// behind the defender (if there is one)
// Dead cards are copied into killed and their slot is emptied
int Field::attackRow(Card attackers[], Card defenders[], Card behind[],
                     std::vector<Card>& killed) {
    int scaleDamage = 0;
    for (int i = 0; i < 4; i++) {
        if (attackers[i].isNull()) continue;
        int attack = attackers[i].getAttack();
        if (attack == 0) continue;

        // Spades hits i - 1 to i + 1, clipped at the edges
        int first = i, last = i;
        if (attackers[i].getSuit() == Suit::Spades) {
            first = std::max(0, i - 1);
            last = std::min(3, i + 1);
        }

        for (int t = first; t <= last; t++) {
            if (defenders[t].isNull()) {
                scaleDamage += attack;
                continue;
            }

            int overkill = defenders[t].takeDamage(attack);
            if (defenders[t].getHealth() == 0) {
                killed.push_back(defenders[t]);
                defenders[t] = Card();
            }

            // overkill goes to the card behind; lost if there isn't one
            if (overkill > 0 && behind != nullptr && !behind[t].isNull()) {
                behind[t].takeDamage(overkill);
                if (behind[t].getHealth() == 0) {
                    killed.push_back(behind[t]);
                    behind[t] = Card();
                }
            }
        }
    }
    return scaleDamage;
}


int Field::runCombat(std::vector<Card>& playerKilled) {
    std::vector<Card> enemyKilled; 
    int scale = attackRow(playerFieldCards, opponentFieldCards[0], opponentFieldCards[1], enemyKilled);

    for (int i = 0; i < 4; i++) {
        if (!opponentFieldCards[1][i].isNull() && opponentFieldCards[0][i].isNull()) {
            opponentFieldCards[0][i] = opponentFieldCards[1][i];
            opponentFieldCards[1][i] = Card();
        }
    }

    scale -= attackRow(opponentFieldCards[0], playerFieldCards, nullptr, playerKilled);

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

Card Field::sacrifice(int pos) {
    if (pos < 0 || pos >= 4 || playerFieldCards[pos].isNull()) {
        throw std::logic_error("cannot sacrifice from position: " + std::to_string(pos));
    }
    Card c = playerFieldCards[pos];
    playerFieldCards[pos] = Card();
    return c;
}