#include "Gui.h"
#include "FEHLCD.h"
#include "FEHImages.h"

Gui::Gui(){
    // initialize the default state
    state_ = GameState::MAIN_MENU;

    // hardcode the button values for each menu/field type in the game
    
    // main menu buttons
    mainButtons_.createButton(ButtonType::MATCH, {112, 133, 207, 190}); // play
    mainButtons_.createButton(ButtonType::TUTORIAL, {17, 167, 96, 214}); // tutorial
    mainButtons_.createButton(ButtonType::STATS, {224, 167, 302, 214}); // stats
    mainButtons_.createButton(ButtonType::QUIT, {310, 3, 316, 8}); // quit
    
    // stats buttons
    statsButtons_.createButton(ButtonType::MAIN_MENU, {8, 206, 52, 225}); // Main menu
    
    // match/field buttons
    fieldButtons_.createButton(ButtonType::MAIN_MENU, {229, 11, 310, 30}); // Main menu
    fieldButtons_.createButton(ButtonType::END_TURN, {229, 153, 310, 173});

    // Tutorial
    // tutorialButtons_.createButton(ButtonType::TUTORIAL_NEXT, {10, 10, 100, 30});
    tutorialButtons_.createButton(ButtonType::MAIN_MENU, {297, 13, 303, 19});

    // shop buttons
    // TODO: ADD SHOP BUTTONS

}

// read the name
void Gui::setGameState(GameState state)
{
    state_ = state;
}

// read the name again
GameState Gui::getGameState()
{
    return state_;
}

// Calls a function based on where the mouse-clic occurred and what gamestate we are in
ButtonType Gui::checkForUpdates(int clickX, int clickY) {
    // Initialize the default state to NONE. Only updates to something else if a condition is fulfilled later (no need for a default statement).
    ButtonType pressed = ButtonType::NONE;

    // Check current gamestate
    switch (state_) {

        // Menu gamestate
        case GameState::MAIN_MENU:
            pressed = mainButtons_.getPressed(clickX, clickY);
            // Check which button was pressed
            switch (pressed) {
                case ButtonType::MATCH: // match pressed
                    startGame();
                    break;
                case ButtonType::TUTORIAL: // tutorial pressed
                    goToTutorial();
                    break;
                case ButtonType::STATS: // stats pressed
                    goToStatistics();
                    break;
                case ButtonType::QUIT: // quit pressed
                    quitGame();
                    break;
                default:
                    break;
            }
            break;

        // Stats gamestate
        case GameState::STATS:
            pressed = statsButtons_.getPressed(clickX, clickY);
            switch (pressed) {
                case ButtonType::MAIN_MENU: // main menu pressed
                    goToMainMenu();
                    break;
                default:
                    break;
            }
            break;

        // Match gamestate
        case GameState::MATCH:
            pressed = fieldButtons_.getPressed(clickX, clickY);
            switch (pressed) {
                case ButtonType::END_TURN:
                    goToMainMenu();
                    break;
                case ButtonType::MAIN_MENU:
                    goToMainMenu();
                    break;
                default:
                    break;
            }
            break;

        // Tutorial Gamestate
        case GameState::TUTORIAL:
            pressed = tutorialButtons_.getPressed(clickX, clickY);
            switch (pressed) {
                case ButtonType::MAIN_MENU:
                    goToMainMenu();
                    break;
                default:
                    break;
            }
            break;

            
        case GameState::SHOP:
            pressed = tutorialButtons_.getPressed(clickX, clickY);
            switch (pressed) {

                // TODO: ADD SHOP BUTTON RESPONSES

                default:
                    break;
            }
            break;
    }

    return pressed;
}

// placeholder functions that will be called based on the button that was pressed.
void Gui::startGame()
{
    state_ = GameState::MATCH;
    LCD.Clear();
    FEHImage background;
    background.Open("img/menu_field.png");
    background.Draw(0, 0);
    background.Close();
}

void Gui::goToMainMenu()
{
    state_ = GameState::MAIN_MENU;
    LCD.Clear();
    FEHImage background;
    background.Open("img/menu_main.png");
    background.Draw(0, 0);
    background.Close();
}

void Gui::goToTutorial()
{
    state_ = GameState::TUTORIAL;
    LCD.Clear();
    FEHImage background;
    background.Open("img/instructions_4.png");
    background.Draw(0, 0);
    background.Close();
}

void Gui::goToStatistics()
{
    state_ = GameState::STATS;
    LCD.Clear();
    FEHImage background;
    background.Open("img/menu_statistics.png");
    background.Draw(0, 0);
    background.Close();
}

void Gui::quitGame()
{
    state_ = GameState::QUIT;
}
