#include "Field.h"
#include "Card.h"
#include "Deck.h"

#include "FEHLCD.h"
#include <FEHImages.h>
#include <FEHUtility.h>
#include "FEHKeyboard.h"
#include <string>
#include <cstring>
#include <math.h>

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


// CONSTRUCTOR
Field::Field(char* background_file_path)
{
    round_number = 1;

    // set to 10 so that damage meter is full and balanced at the start.
    player_damage = 10;
    opponent_damage = 10;

    energy = 0;

    deck_size = 0;
    cards_remaining_in_deck = 0;

    background_path = background_file_path;
}

// GAME INFORMATION
void Field::set_round_number(int round)
{
    if (round >= 1)
    {
        round_number = round;
    }
}

int Field::get_round_number() const
{
    return round_number;
}

// HEALTH
void Field::set_player_damage(int damage)
{
    if (damage >= 0)
    {
        player_damage = damage;
    }
}

void Field::set_opponent_damage(int damage)
{
    if (damage >= 0)
    {
        opponent_damage = damage;
    }
}

int Field::get_player_damage() const
{
    return player_damage;
}

int Field::get_opponent_damage() const
{
    return opponent_damage;
}

// ENERGY
void Field::set_energy(int amount)
{
    if (amount >= 0)
    {
        energy = amount;
    }
}

int Field::get_energy() const
{
    return energy;
}

// CARD MANAGEMENT
void Field::set_player_field_card(int position, Card card)
{
    if (position >= 0 && position < 4)
    {
        player_field_Cards[position] = card;
    }
}

void Field::set_opponent_field_card(int row, int position, Card card)
{
    if (row >= 0 && row < 2 &&
        position >= 0 && position < 4)
    {
        opponent_field_Cards[row][position] = card;
    }
}

Card Field::get_player_field_card(int position) const
{
    if (position >= 0 && position < 4)
    {
        return player_field_Cards[position];
    }

    return Card();
}

Card Field::get_opponent_field_card(int row, int position) const
{
    if (row >= 0 && row < 2 &&
        position >= 0 && position < 4)
    {
        return opponent_field_Cards[row][position];
    }

    return Card();
}

// RENDERING
void Field::render_background(char file_path[50])
{
    if (strcat(file_path, "") == 0)
    {
        return;
    }
    FEHImage field;
    field.Open(file_path);
    field.Draw(0, 0);
    field.Close();
}


void Field::render_field()
{
    // Render the cards in the 4 slots for each player
    for (int i = 0; i < 4; i++)
    {
        // TODO: Figure out how to determine if the card in the array is empty or not
        // If it's NOT an empty slot, draw the card.
        // Draw player's cards
        if (player_field_Cards[i] != NULL)
        {
            player_field_Cards[i].draw(PLAYER_FIELD_COORDINATES[i][0], PLAYER_FIELD_COORDINATES[i][0]);
        }

        // Draw opponent's frontline cards
        if (opponent_field_Cards[i][0] != NULL)
        {
            opponent_field_Cards[i][0].draw(OPPONENT_FIRST_FIELD_COORDINATES[i][0], OPPONENT_FIRST_FIELD_COORDINATES[i][0]);
        }
        
        // Draw opponent's backline cards
        if (opponent_field_Cards[i][1] != NULL)
        {
            opponent_field_Cards[i][1].draw(OPPONENT_SECOND_FIELD_COORDINATES[i][0], OPPONENT_SECOND_FIELD_COORDINATES[i][0]);
        }
    }
}


void Field::render_energy()
{
    // hard-code the hex color and scale of the rich-blue of energy
    LCD.SetFontColor(0x009AFA);
    LCD.SetFontScale(0.5);
    LCD.WriteAt(get_energy(), ENERGY_COORDINATES[0], ENERGY_COORDINATES[1]);
}

// TODO: Figure out some way to render the deck... Or at least deck-count. Unsure if that's going to be part of field or Deck
// void Field::render_deck()
// {
    
//     // get size of deck and deck of total_size
//     const char* deckstring = (to_string(cards_remaining_in_deck) + "/" + to_string(deck_size)).c_str();
//     LCD.SetFontColor(0x3C4468);
//     LCD.WriteAt(deckstring, 282-(strlen(deckstring)*2), 55);
//     if (cards_remaining_in_deck > 0){
//            // draw card-back        
//     }
// }


void Field::render_health()
{
    int net_damage = get_player_damage() - get_opponent_damage();
    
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


void Field::render()
{
    // Render background.
    render_background(background_path);

    // Render cards.
    render_field();

    // Render energy.
    render_energy();

    // Render health.
    render_health();
}
