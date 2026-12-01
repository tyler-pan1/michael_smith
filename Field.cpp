#include "Field.h"
#include "Card.h"

namespace{
    // Player card positions
const int PLAYER_FIELD_COORDINATES[4][2] =
{
    {120, 129},
    {152, 129},
    {184, 129},
    {216, 129},
};

// Opponent front card positions
const int OPPONENT_FIRST_FIELD_COORDINATES[4][2] =
{
    {120, 80},
    {152, 80},
    {184, 80},
    {216, 80},
};

// Opponent back card positions
const int OPPONENT_SECOND_FIELD_COORDINATES[4][2] =
{
    {130, 50},
    {130, 50},
    {130, 50},
    {130, 50},
};

} // namespace ends

Field::Field() {
    // empty?
}

void Field::renderField()
{
    // Render the cards in the 4 slots for each player
    for (int i = 0; i < 4; i++)
    {
        // TODO: Figure out how to determine if the card in the array is empty or not
        // If it's NOT an empty slot, draw the card.
        // Draw player's cards
        if (playerFieldCards[i].isNull())
        {
            playerFieldCards[i].draw(PLAYER_FIELD_COORDINATES[i][0], PLAYER_FIELD_COORDINATES[i][0]);
        }

        // Draw opponent's frontline cards
        if (opponentFieldCards[i][0].isNull())
        {
            opponentFieldCards[i][0].draw(OPPONENT_FIRST_FIELD_COORDINATES[i][0], OPPONENT_FIRST_FIELD_COORDINATES[i][0]);
        }
        
        // Draw opponent's backline cards
        if (opponentFieldCards[i][1].isNull())
        {
            opponentFieldCards[i][1].draw(OPPONENT_SECOND_FIELD_COORDINATES[i][0], OPPONENT_SECOND_FIELD_COORDINATES[i][0]);
        }
    }
}