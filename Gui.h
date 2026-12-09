#ifndef GUI_H
#define GUI_H

#include "Button.h"
#include "Match.h" // needed for payoutbreakdown
#include <string>

// GameState enum holds all possible game states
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

/*
FileData (struct)
Stores the player's cumulative game statistics.

wins: Total number of matches won.
losses: Total number of matches lost.
damDealt: Total damage dealt to opponents.
damTaken: Total damage received from opponents.
energyUsed: Total energy spent throughout all matches.
cardsPlayed: Total number of cards played.
cardsSacrificed: Total number of cards sacrificed.

Used to store, transfer, and display statistics.
*/
struct FileData {
    int wins;
    int losses;
    int damDealt;
    int damTaken;
    int energyUsed;
    int cardsPlayed;
    int cardsSacrificed;
};



/*
Gui (class)
Author: Joshua H

GUI class that handles rendering and navigation between the different screens of the game

Maintains the current GameState and manages separate Button objects for each GameState.
This allows buttons to be created and checked independently depending on the state.

Also handles mouse-click detection, number rendering, and loading player statistics 
to the GUI.

Screen transitions are handled through individual and dedicated functions, which change
the game state and prepare the necessary backgrounds/overlays and buttons.

Sources:
    None
*/
class Gui {
public:
    /*
    Default, constructor. Initializes the GUI and sets up the initial game state and 
    associated screen information.
    */
    Gui();

    // ensures state_ = state
    void setGameState(GameState state);

    // returns state_
    GameState getGameState();

    /*
    Checks whether a mouse click occured on a button

    Parameters:
        clickX: X-coordinate of the mouse click.
        clickY: Y-coordinate of the mouse click.

    Returns:
        ButtonPress containing the type and index of the button pressed.
        Returns {NONE, -1} if the click does not correspond to a button.

    Used to determine which GUI action should be performed after a mouse click.
    */
    ButtonPress checkForUpdates(int clickX, int clickY);

    /*
    Renders an integer onto the screen using individual digit sprites.

    Parameters:
        number: Integer to display.
        font_type: Root filename of the digit images. It is assumed images are
            stored in the "/img/font/" directory. 
            e.g. "win_" references "/img/font/win_0.png", "/img/font/win_1", etc.
        startCoordinates: Starting (x, y) coordinate pair of the number.
        endCoordinates: Ending (x, y) coordinate pair of the number.
        width: Pixel width of each digit.
        space: Pixel width between each rendered digit
        justification: Determines alignment of the number.
                       0 = left justified
                       1 = right justified.
                       2 = center justified.
                       Defaults to 0.

    Used to display numbers such as statistics, damage, energy, and other gameplay values.
    */
    void writeNumber(int number, std::string font_type, const int startCoordinates[2], const int endCoordinates[2], int width, int space, int justification = 0);

    // Loads saved player statistics into the GUI.
    void loadDataIntoGui(const FileData& d);

    // functions that are called from button presses
    // Starts a new game and transitions to the match screen.
    void startGame();

    /*
    Transitions to the tutorial screen at the specified page number
    Parameters:
        tutorialImageNumber: Number identifying the tutorial image/page to display.
    */
    void goToTutorial(int tutorialImageNumber);

    // Transitions to the statistics screen.
    void goToStatistics();

    // Transitions to the main menu
    void goToMainMenu();

    // Transitions to the credits screen
    void goToCredits();

    // Transitions to the shop screen
    void goToShop();

    // Returns to the shop screen. Used after opening a pack, since we never really left 
    // the shop We wanted to make sure shop state before and after the pack were the 
    // same (just with the shop updated)
    void returnToShop();

    // Transitions to the card/upgrade pack screen
    void goToPack();

    // Transitions to the quit state
    void quitGame();

    /*
    Transitions to the win screen and displays the results of the match.

    Parameters:
        payout: PayoutBreakdown containing the rewards earned from the match.
        roundNum: Number of rounds completed in the match.
    */
    void goToWinScreen(const PayoutBreakdown& payout, const int roundNum);

    
    /*
    Transitions to the lose screen and displays the player's match statistics.

    Parameters:
        stats: FileData struct containing the statistics from the match.
    */
    void goToLoseScreen(FileData stats, int roundNumber);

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