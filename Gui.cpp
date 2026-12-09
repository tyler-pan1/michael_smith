#include "Gui.h"
#include "FEHLCD.h"
#include "FEHImages.h"
#include <string>
#include "Card.h"
#include "Shop.h"
#include "math.h"
#include "Player.h"
#include "Match.h"

// stats number coordinate constants
const int statsWinCoords[2] = {125, 54};
const int statsLoseCoords[2] = {281, 54};
const int statsDmgDealtCoords[2] = {299, 121};
const int statsDmgTakenCoords[2] = {299, 136};
const int statsEnergyUsedCoords[2] = {299, 151};
const int statsCardsPlayedCoords[2] = {299, 166};
const int statsCardsSacrificedCoords[2] = {299, 181};

// win screen number coordinate constants
const int winXCoord = 242;
const int winRoundNumCoords[2] = {winXCoord, 62};
const int winBaseCoords[2] = {winXCoord, 73};
const int winOverkillCoords[2] = {winXCoord, 85};
const int winGoldCoords[2] = {winXCoord, 97};
const int winSpeedrunnerCoords[2] = {winXCoord, 122};
const int winHoarderCoords[2] = {winXCoord, 134};
const int winPacifistCoords[2] = {winXCoord, 147};
const int winPerfectionistCoords[2] = {winXCoord, 158};
const int winTotalCoords[2] = {winXCoord, 170};

// defeat screen number coordinate constants
const int defeatXCoord = 263;
const int roundNumberLostCoords[2] = {defeatXCoord, 84};
const int defeatDamTakenCoords[2] = {defeatXCoord, 97};
const int defeatDamDealtCoords[2] = {defeatXCoord, 110};
const int defeatEnergyUsedCoords[2] = {defeatXCoord, 123};
const int defeatCardsPlayed[2] = {defeatXCoord, 136};
const int defeatCardsSacrificed[2] = {defeatXCoord, 149};

Gui::Gui(){
    // initialize the default state. Opens to menu and sets tutorial steps to 0
    state_ = GameState::MAIN_MENU;
    instructionStepNum_ = 0;

    // hardcode the button values for each menu/field type in the game
    
    // main menu buttons
    mainButtons_.createButton(ButtonType::MATCH, {112, 133, 207, 190}); // play
    mainButtons_.createButton(ButtonType::TUTORIAL, {17, 167, 96, 214}); // tutorial
    mainButtons_.createButton(ButtonType::STATS, {224, 167, 302, 214}); // stats
    mainButtons_.createButton(ButtonType::CREDITS, {141, 204, 178, 214}); // credits
    mainButtons_.createButton(ButtonType::QUIT, {310, 3, 316, 8}); // quit
    
    // stats buttons
    statsButtons_.createButton(ButtonType::MAIN_MENU, {8, 206, 52, 225}); // Main menu
    
    // match/field buttons
    fieldGuiButtons_.createButton(ButtonType::MAIN_MENU, {229, 11, 310, 30}); // Main menu
    fieldGuiButtons_.createButton(ButtonType::END_TURN, {229, 153, 310, 173}); // end turn

    // Tutorial
    tutorialButtons_.createButton(ButtonType::TUTORIAL_NEXT, {0, 0, 268, 240}); // next tutorial page
    tutorialButtons_.createButton(ButtonType::TUTORIAL_NEXT, {268, 20, 320, 240}); // next tutorial page
    tutorialButtons_.createButton(ButtonType::MAIN_MENU, {301, 12, 308, 19}); // Main Menu
    
    // Credits
    creditsButtons_.createButton(ButtonType::MAIN_MENU, {297, 13, 303, 19}); // Main menu

    // buttons for each card in hand
    handButtons_.createButton(ButtonType::HAND, {8, 197, 23, 233}, 0); // 0-based indexing; Farthest left
    handButtons_.createButton(ButtonType::HAND, {26, 197, 40, 233}, 1); 
    handButtons_.createButton(ButtonType::HAND, {45, 197, 59, 233}, 2); 
    handButtons_.createButton(ButtonType::HAND, {62, 197, 77, 233}, 3); 
    handButtons_.createButton(ButtonType::HAND, {80, 197, 95, 233}, 4); 
    handButtons_.createButton(ButtonType::HAND, {98, 197, 113, 233}, 5); 
    handButtons_.createButton(ButtonType::HAND, {116, 197, 131, 233}, 6); 
    handButtons_.createButton(ButtonType::HAND, {135, 197, 149, 233}, 7); 
    handButtons_.createButton(ButtonType::HAND, {152, 197, 167, 233}, 8); 
    handButtons_.createButton(ButtonType::HAND, {170, 197, 185, 233}, 9); 
    handButtons_.createButton(ButtonType::HAND, {188, 197, 203, 233}, 10); 
    handButtons_.createButton(ButtonType::HAND, {206, 197, 221, 233}, 11); 
    handButtons_.createButton(ButtonType::HAND, {224, 197, 239, 233}, 12); 
    handButtons_.createButton(ButtonType::HAND, {242, 197, 257, 233}, 13); 
    handButtons_.createButton(ButtonType::HAND, {260, 197, 275, 233}, 14); 
    handButtons_.createButton(ButtonType::HAND, {278, 197, 293, 233}, 15); 
    handButtons_.createButton(ButtonType::HAND, {296, 197, 311, 233}, 16); //farthest right (17th card)

    // Field slot buttons
    fieldSlotButtons_.createButton(ButtonType::FIELD_SLOT, {84, 127, 103, 155}, 0); // farthest left
    fieldSlotButtons_.createButton(ButtonType::FIELD_SLOT, {119, 127, 138, 155}, 1);
    fieldSlotButtons_.createButton(ButtonType::FIELD_SLOT, {153, 127, 172, 155}, 2);
    fieldSlotButtons_.createButton(ButtonType::FIELD_SLOT, {187, 127, 206, 155}, 3); // farthest right

    // shop buttons
    // permanent upgrade
    shopSlotButtons_.createButton(ButtonType::SHOP_SLOT, {38, 50, 101, 149}, 0); // Upgrade image
    shopSlotButtons_.createButton(ButtonType::SHOP_SLOT, {48, 166, 91, 178}, 0); // upgrade text

    // packs
    shopSlotButtons_.createButton(ButtonType::SHOP_SLOT, {154, 60, 217, 159}, 1); // farthest left pack image
    shopSlotButtons_.createButton(ButtonType::SHOP_SLOT, {167, 174, 207, 186}, 1); // farthest left price

    shopSlotButtons_.createButton(ButtonType::SHOP_SLOT, {238, 60, 301, 159}, 2); // farthest right
    shopSlotButtons_.createButton(ButtonType::SHOP_SLOT, {248, 174, 291, 186}, 2); // farthest right
    
    shopButtons_.createButton(ButtonType::RE_ROLL, {159, 202, 294, 227}); // upgrade text
    shopButtons_.createButton(ButtonType::LEAVE_SHOP, {8, 206, 61, 229}); // upgrade text

    // pack buttons
    packSlotButtons_.createButton(ButtonType::PACK_SLOT, {47, 26, 94, 150}, 0); // farthest left
    packSlotButtons_.createButton(ButtonType::PACK_SLOT, {137, 26, 184, 150}, 1);
    packSlotButtons_.createButton(ButtonType::PACK_SLOT, {226, 26, 273, 150}, 2); // farthest right
    // skip
    packSlotButtons_.createButton(ButtonType::ENTER_SHOP, {9, 164, 56, 192}); // farthest right

    // win screen buttons
    winButtons_.createButton(ButtonType::WIN_CONTINUE, {172, 189, 243, 206}); // shop buton
    winButtons_.createButton(ButtonType::MAIN_MENU, {76, 189, 147, 206}); // gotomain menu button

    // lose screen buttons
    loseButtons_.createButton(ButtonType::MAIN_MENU, {100, 168, 219, 191}); // quit button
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
ButtonPress Gui::checkForUpdates(int clickX, int clickY) {
    // Initialize the default state to NONE. Only updates to something else if a condition is fulfilled later (no need for a default statement).
    // defaults to index of -1 as well
    ButtonPress pressed = {ButtonType::NONE, -1};

    Card selectedCard;
    int numTutorialImages = 14;

    // Check current gamestate
    switch (state_) {

        // Menu gamestate
        case GameState::MAIN_MENU:
            pressed = mainButtons_.getPressed(clickX, clickY);
            // Check which button was pressed
            switch (pressed.type) {
                case ButtonType::MATCH: // match pressed
                    startGame();
                    break;
                case ButtonType::TUTORIAL: // tutorial pressed
                    instructionStepNum_ = 0;
                    goToTutorial(instructionStepNum_);
                    break;
                case ButtonType::STATS: // stats pressed
                    goToStatistics();
                    break;
                case ButtonType::CREDITS: // Credits pressed
                    goToCredits();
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
            switch (pressed.type) {
                case ButtonType::MAIN_MENU: // main menu pressed
                    goToMainMenu();
                    break;
                default:
                    break;
            }
            break;

        // Match gamestate
        case GameState::MATCH:
            // Check hands first
            pressed = handButtons_.getPressed(clickX, clickY);
            // if it's not a hand button that was pressed, check field slots
            if (pressed.type == NONE){
                pressed = fieldSlotButtons_.getPressed(clickX, clickY);
            }
            // if it's neither of the previous two, then we check to see if it was a gui button.
            if (pressed.type == NONE) {
                pressed = fieldGuiButtons_.getPressed(clickX, clickY);
            }
            switch (pressed.type) {
                case ButtonType::END_TURN:
                    // printf("COMBAT BUTTON PRESSED\n");
                    break;
                case ButtonType::MAIN_MENU:
                    goToMainMenu();
                    break;
                case ButtonType::HAND:
                    // printf("HAND:");
                    // printf(std::to_string(pressed.index).c_str());
                    // printf("\n");
                    break;
                case ButtonType::FIELD_SLOT:
                    // printf("FIELD: ");
                    // printf(std::to_string(pressed.index).c_str());
                    // printf("\n");
                    break;
                default:
                    break;
            }
            break;

        // Tutorial Gamestate
        case GameState::TUTORIAL:
            pressed = tutorialButtons_.getPressed(clickX, clickY);
            switch (pressed.type) {
                case ButtonType::MAIN_MENU:
                    goToMainMenu();
                    break;
                case ButtonType::TUTORIAL_NEXT:
                    instructionStepNum_++;
                    // Always loop through the instructions until exited.
                    goToTutorial(instructionStepNum_%numTutorialImages);
                    break;
                default:
                    break;
            }
            break;
            
        // Tutorial Gamestate
        case GameState::CREDITS:
            pressed = tutorialButtons_.getPressed(clickX, clickY);
            switch (pressed.type) {
                case ButtonType::MAIN_MENU:
                    goToMainMenu();
                    break;
                default:
                    break;
            }
            break;

        // shop gamestate
        case GameState::SHOP:
            // check to see if any regular shop-buttons are pressed
            pressed = shopButtons_.getPressed(clickX, clickY);
            // if not, then check to see if it's a pack/upgrade
            if (pressed.type == NONE) {
                pressed = shopSlotButtons_.getPressed(clickX, clickY);
            }
            switch (pressed.type) {
                case ButtonType::RE_ROLL:
                    // printf("reroll");
                    break;
                case ButtonType::LEAVE_SHOP:
                    // printf("LEAVE SHOP");
                    player.setMatchNumber(player.getMatchNumber() + 1);
                    startGame();
                    break;
                case ButtonType::SHOP_SLOT:
                    // printf("SHOP SLOT!: ");
                    // printf(std::to_string(pressed.index).c_str());
                    if (pressed.index >= 1){
                        goToPack();
                    }
                    break;

                default:
                    break;
            }
            break;
        
        // win screen game state
        case GameState::WIN_SCREEN:
            pressed = winButtons_.getPressed(clickX, clickY);
            if (pressed.type == ButtonType::WIN_CONTINUE) {
                goToShop();
            }
            else if (pressed.type == ButtonType::MAIN_MENU) {
                goToMainMenu();
            }
            break;

        case GameState::LOSE_SCREEN:
            pressed = loseButtons_.getPressed(clickX, clickY);
            if (pressed.type == ButtonType::MAIN_MENU) {
                goToMainMenu();
            }
            break;

            
        case GameState::PACK:
            // check to see if any regular shop-buttons are pressed
            pressed = packSlotButtons_.getPressed(clickX, clickY);
            // if none, check hand buttons
            if (pressed.type == ButtonType::NONE){
                pressed = handButtons_.getPressed(clickX, clickY);
            }
            switch (pressed.type) {
                case ButtonType::ENTER_SHOP:
                    // printf("returntotshop\n");
                    returnToShop();
                    break;
                case ButtonType::PACK_SLOT:
                    // printf("bought");
                    break;
                case ButtonType::HAND:
                    // main should take care of this
                    break;
                default:
                    // printf("NONE!!");
                    break;
            }
            break;
    }

    return pressed;
}

void Gui::writeNumber(int number, std::string font_type, const int startCoordinates[2], const int endCoordinates[2], int width, int space, int justificaion){
    static FEHImage path[10];
    std::string filePath;
    // open the images
    for (int i = 0; i < 10; i++) {
        filePath =  std::string("img/fonts/") + font_type.c_str() + std::to_string(i).c_str()
                    + std::string(".png");
        path[i].Open(filePath.c_str());
    }

    int numDigits = 1;
    // because we're using log, we need to make sure it's not 0. If it's 0 or lower, we just default number of digits to 1;
    if (number > 0) {
        numDigits = static_cast<int>(std::floor(std::log10(number))+1);
    }

    // left justified
    if (justificaion == 0){
        for (int j = numDigits; 0 < j; j--){
            int writeNum = number%10;
            number = (number-writeNum)/10;
            path[writeNum].Draw(startCoordinates[0]+((j-1)*(width+space)), startCoordinates[1]);
        }
    // right justified
    } else if (justificaion == 1) {
        for (int j = 0; j < numDigits; j++){
            int writeNum = number%10;
            number = (number-writeNum)/10;

            path[writeNum].Draw(startCoordinates[0]-((j)*(width+space))-width+1, startCoordinates[1]);
        }
    // center justified
    } else {
        // round down
        int startingX = startCoordinates[0] + ((endCoordinates[0] - startCoordinates[0]) - numDigits*(width + space))/2;
        int startingY = startCoordinates[1] + (endCoordinates[1] - startCoordinates[1]);
        for (int j = numDigits; 0 < j; j--){
            int writeNum = number%10;
            number = (number-writeNum)/10;

            path[writeNum].Draw(startingX+((j-1)*(width+space)), startingY);
        }
    }


    // close the images
    for (int i = 0; i < 10; i++) {
        path[i].Close();
    }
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

void Gui::goToTutorial(int tutorialImageNumber)
{
    state_ = GameState::TUTORIAL;
    LCD.Clear();
    FEHImage background;
    std::string fileConcat = "img/menu_tutorial_" + std::to_string((tutorialImageNumber)) + ".png";
    const char* filePath = fileConcat.c_str();
    background.Open(filePath);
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
    FileData f;
    writeNumber(data.wins, "win_", statsWinCoords, statsWinCoords, 12, 1, 1);
    writeNumber(data.losses, "lose_", statsLoseCoords, statsLoseCoords, 12, 1, 1);
    writeNumber(data.damDealt, "gui_", statsDmgDealtCoords, statsDmgDealtCoords, 5, 1, 1);
    writeNumber(data.damTaken, "gui_", statsDmgTakenCoords, statsDmgTakenCoords, 5, 1, 1);
    writeNumber(data.energyUsed, "gui_", statsEnergyUsedCoords, statsEnergyUsedCoords, 5, 1, 1);
    writeNumber(data.cardsPlayed, "gui_", statsCardsPlayedCoords, statsCardsPlayedCoords, 5, 1, 1);
    writeNumber(data.cardsSacrificed, "gui_", statsCardsSacrificedCoords, statsCardsSacrificedCoords, 5, 1, 1);
}

void Gui::goToCredits()
{
    state_ = GameState::CREDITS;
    LCD.Clear();
    FEHImage background;
    background.Open("img/menu_credits.png");
    background.Draw(0, 0);
    background.Close();
}

void Gui::goToWinScreen(const PayoutBreakdown& payout, const int roundNum) {
    state_ = GameState::WIN_SCREEN;
    FEHImage background;
    background.Open("img/menu_match_win.png");
    background.Draw(0, 0);
    background.Close();
    
    writeNumber(roundNum, "gui_", winRoundNumCoords, winRoundNumCoords, 5, 1, 0);
    writeNumber(payout.base, "gui_", winBaseCoords, winBaseCoords, 5, 1, 0);
    writeNumber(payout.overkill, "gui_", winOverkillCoords, winOverkillCoords, 5, 1, 0);
    writeNumber(payout.gold, "gui_", winGoldCoords, winGoldCoords, 5, 1, 0);
    writeNumber(payout.speedrunner, "gui_", winSpeedrunnerCoords, winSpeedrunnerCoords, 5, 1, 0);
    writeNumber(payout.hoarder, "gui_", winHoarderCoords, winHoarderCoords, 5, 1, 0);
    writeNumber(payout.pacifist, "gui_", winPacifistCoords, winPacifistCoords, 5, 1, 0);
    writeNumber(payout.perfectionist, "gui_", winPerfectionistCoords, winPerfectionistCoords, 5, 1, 0);
    writeNumber(payout.total, "gui_", winTotalCoords, winTotalCoords, 5, 1, 0);
}

void Gui::goToLoseScreen(FileData stats, int roundNumber) {
    state_ = GameState::LOSE_SCREEN;
    FEHImage background;
    background.Open("img/menu_match_defeat.png");
    background.Draw(0, 0);
    background.Close();
    writeNumber(roundNumber, "gui_", roundNumberLostCoords, roundNumberLostCoords, 5, 1, 1);
    writeNumber(stats.damTaken, "gui_", defeatDamTakenCoords, defeatDamTakenCoords, 5, 1, 1);
    writeNumber(stats.damDealt, "gui_", defeatDamDealtCoords, defeatDamDealtCoords, 5, 1, 1);
    writeNumber(stats.energyUsed, "gui_", defeatEnergyUsedCoords, defeatEnergyUsedCoords, 5, 1, 1);
    writeNumber(stats.cardsPlayed, "gui_", defeatCardsPlayed, defeatCardsPlayed, 5, 1, 1);
    writeNumber(stats.cardsSacrificed, "gui_", defeatCardsSacrificed, defeatCardsSacrificed, 5, 1, 1);
}

void Gui::goToShop()
{
    state_ = GameState::SHOP;
    LCD.Clear();
    FEHImage background;
    background.Open("img/menu_shop.png");
    background.Draw(0, 0);
    background.Close();
}

void Gui::returnToShop()
{
    state_ = GameState::SHOP;
}

void Gui::goToPack()
{
    state_ = GameState::PACK;
}


void Gui::quitGame()
{
    state_ = GameState::QUIT;
}

void Gui::loadDataIntoGui(const FileData& d) {
    data = d;
}