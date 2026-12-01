#ifndef GUI_H
#define GUI_H

#include "Deck.h"
#include "Card.h"
#include "FEHRandom.h"
#include <stdexcept>
#include <vector>


enum GameState{
    MAIN_MENU,
    STATS,
    TUTORIAL,
    MATCH,
    SHOP,
};

class Gui {
    public:
        Gui();
        GameState checkForUpdate(GameState state);
};





#endif