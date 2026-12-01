#ifndef FIELD_H
#define FIELD_H

#include "Card.h"

class Field
{
private:

    // Game Information
    int round_number;

    // Health
    int player_damage;
    int opponent_damage;

    // Field Cards
    Card player_field_Cards[4];
    Card opponent_field_Cards[2][4];

    // Energy
    int energy;

    // Deck Information
    int deck_size;
    int cards_remaining_in_deck;

    // Background
    char* background_path;


public:
    // CONSTRUCTOR
    Field(char* background_file_path= "img/play_field.png");

    // GAME INFORMATION
    void set_round_number(int round);
    int get_round_number() const;

    // HEALTH
    void set_player_damage(int damage);
    void set_opponent_damage(int damage);
    int get_player_damage() const;
    int get_opponent_damage() const;

    // ENERGY
    void set_energy(int amount);
    int get_energy() const;

    // FIELD CARDS
    void set_player_field_card(int position, Card card);
    void set_opponent_field_card(int row, int position, Card card);
    Card get_player_field_card(int position) const;
    Card get_opponent_field_card(int row, int position) const;

    // RENDERING
    void render_background(char file_path[50]);
    void render_field();
    void render_energy();
    void render_health();

    void render();

};

#endif
