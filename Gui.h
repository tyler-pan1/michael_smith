#ifndef GUI_H
#define GUI_H

#include "Button.h"
#include "Match.h" // needed for payoutbreakdown
#include <string>

// All possible game states
enum class GameState {
    MAIN_MENU,
    STATS,
    TUTORIAL,
    MATCH,
    WIN_SCREEN,
    LOSE_SCREEN,
    SHOP,
    PACK,
    CREDITS,
    QUIT,
};

struct FileData {
    int wins;
    int losses;
    int damDealt;
    int damTaken;
    int energyUsed;
    int cardsPlayed;
    int cardsSacrificed;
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
    ButtonPress checkForUpdates(int clickX, int clickY);

    // writes a number onto the screen in a given location with a given separation between numbers.
    // font type is just the root-name of the number image (it also automatically assumes that it exists in the /img/font folder)
    //. e.g. "win_", which will reference "win_0", "win_1"...
    // justificaiton: 0=left; 1=right
    void writeNumber(int number, std::string font_type, const int startCoordinates[2], const int endCoordinates[2], int width, int space, int justification = 0);

    //load stats from file into gui
    void loadDataIntoGui(const FileData& d);

    // functions that are called from button presses
    void startGame();
    void goToTutorial(int tutorialImageNumber);
    void goToStatistics();
    void goToMainMenu();
    void goToCredits();
    void goToShop();
    void returnToShop();
    void goToPack();
    void quitGame();
    void goToWinScreen(const PayoutBreakdown& payout, const int roundNum);
    void goToLoseScreen(FileData stats);

private:
    // new button sets for each state
    Button mainButtons_;
    Button tutorialButtons_;
    Button statsButtons_;
    Button creditsButtons_;
    Button shopButtons_;
    Button upgradesButtons_;
    Button fieldGuiButtons_;
    
    // Buttons relating to cards
    Button fieldSlotButtons_;
    Button handButtons_;
    
    // Buttons relating to shop cards
    Button shopSlotButtons_;
    Button packSlotButtons_;
    
    // Buttons on the win/lose screens
    Button winButtons_;
    Button loseButtons_;

    // set the game state
    GameState state_;

    // Used for the multiple tutorial pages
    int instructionStepNum_;

    // stats container
    FileData data;
};

#endif