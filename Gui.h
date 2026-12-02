#ifndef GUI_H
#define GUI_H

#include "Button.h"

// All possible game states. Rename or add entries to match your game.
enum class GameState {
    MAIN_MENU,
    STATS,
    TUTORIAL,
    MATCH,
    SHOP,
    QUIT,
};

class Gui {
public:
    // No parameters
    Gui();

    // Set the state of the game
    void setGameState(GameState state);

    // Get the current game-state
    GameState getGameState();

    // called on mouse-click. Returns the type of button that was pressed (or None if none was pressed)
    ButtonType checkForUpdates(int clickX, int clickY);

private:
    // new button sets for each state
    Button mainButtons_;
    Button tutorialButtons_;
    Button statsButtons_;
    Button fieldButtons_;
    Button shopButtons_;

    // set the game state
    GameState state_;

    // functions that are called from button presses
    void startGame();
    void goToTutorial();
    void goToStatistics();
    void goToMainMenu();
    void quitGame();
};

#endif
