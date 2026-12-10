#include "FEHLCD.h"
#include <FEHImages.h>
#include <fstream>
#include <GUI.h>
#include <Button.h>
#include "FEHUtility.h" 
#include "Card.h"
#include "Match.h"
#include "Field.h"
#include "Player.h"
#include "Enemy.h"
#include "Shop.h"

using namespace std;

const std::string STATS_FILE_PATH = "stats.txt";

GameState gameState;
int buttonIndex;
int buttonType;
Player player;
FileData statsRun;
bool printDeckAtEndOfRun = true;

/*
Author: Josh

MAKE SURE TO RENDER THE CURRENT SCREEN BEFORE CALLING THIS FUNCTION
Parameter: gui: the Gui object being used
Waits for the user to click and release before continuing.
Checks gui for updates using click location and updates buttonIndex,
buttonType, and gameState appropriately
*/
void waitForButtonPress(Gui& gui) {
    float x_position, y_position;
    float x_trash, y_trash;
    /* Wait until the user touches the screen */
    while(!LCD.Touch(&x_position,&y_position)) {};
    /* Wait until the touch releases */
    while(LCD.Touch(&x_trash,&y_trash)) {};
    ButtonPress buttonPressed = gui.checkForUpdates(x_position, y_position);
    buttonIndex = buttonPressed.index;
    buttonType = buttonPressed.type;
    gameState = gui.getGameState();
}

/*
Author: Josh

sets player to new Player, essentially reseting all deck, coins, and match progress
resets the stats for the current run as well
*/
void resetGame(){
    player = Player();
    statsRun = {0,0,0,0,0,0,0};
    // Card c = Card(1, Suit::Diamonds, Enhancement::Glass, Edition::Polychrome);
    // for (int i = 0; i<4; i++){
    //     player.getDeck().add(c);
    // }
    //     c = Card(3, Suit::Hearts, Enhancement::Stone);
    // for (int i = 0; i<4; i++){
    //     player.getDeck().add(c);
    // }
    //     c = Card(6, Suit::Spades, Enhancement::Glass);
    // for (int i = 0; i<4; i++){
    //     player.getDeck().add(c);
    // }
}

/*
Author: Tyler

Parameter: path: the file path to the stats file being read
Loads in all members of struct FileData using the format:
Name value
from the data file at relative path path, if there is no file
then initalizes all FileData members to 0
*/
FileData loadStats(const std::string& path = STATS_FILE_PATH);

/*
Author: Tyler

Parameters:
    d: read-only pointer to FileData struct being saved
    path: relative file path to save data from d
Loads all members from d into a text file with the format
Name value
Replaces file contents if not empty,
Creates new file if no file with relative path path exists
*/
void saveStats(const FileData& d, const std::string& path = STATS_FILE_PATH);

int main()
{
    FEHImage mainMenuImage;

    FileData stats = loadStats();

    PayoutBreakdown payoutSave;
    Gui gui;
    gui.loadDataIntoGui(stats);
    Card selectedCard;

    int cardIndex;
    mainMenuImage.Open("img/menu_main.png");
    // initialize on main menu.
    gui.setGameState(GameState::MAIN_MENU);
    
    LCD.Clear();
    mainMenuImage.Draw(0, 0);
    resetGame();

    while (true) {
        // -------------- QUIT ------------------
        if (gameState == GameState::QUIT){
            // printf("quit");
            return(0);
        }

        // -------------- MAIN MENU/TUTORIAL/CREDITS ------------------
        if (gameState == GameState::MAIN_MENU || gameState == GameState::TUTORIAL || gameState == GameState::CREDITS) {
            resetGame();
            waitForButtonPress(gui);
        }

        // -------------- STATS ------------------
        if (gameState == GameState::STATS) {
            gui.loadDataIntoGui(stats);
            waitForButtonPress(gui);
        }
        
        // -------------- MATCH ------------------
        if (gameState == GameState::MATCH) {
            // Match setup phase
            Match match = Match(player.getStartingEnergy());
            match.setHand(player.getDeck().drawHand(player.getHandSize()));
            Field field;
            vector<Card> discard;
            Enemy enemy(player.getMatchNumber());
            enemy.placeStartingCards(field);
            enemy.placeQueueCards(field);
            
            // Match loop
            while (gameState == GameState::MATCH)
            {
                match.render();
                field.renderField();
                waitForButtonPress(gui);
                if (!(gameState == GameState::MATCH)) break;
                match.unhighlightHand();
                // Check to see if a field-slot was selected
                if (buttonType == ButtonType::FIELD_SLOT) {
                    // We know that a field slot was selected so we
                    // check to see if we have an actively selected card
                    if (!selectedCard.isNull()) {
                        // Make sure we have enough energy
                        //check to see if the field card slot is empty
                        // if it's empty, do one final check to see if our selected index is actually part of our hand.
                        if (selectedCard.getCost() <= match.getEnergy() && field.getPlayerFieldCard(buttonIndex).isNull() && (match.getHand().size()) > cardIndex) {
                            // play the card to the field
                            field.setPlayerFieldCard(buttonIndex, match.popCard(cardIndex));
                            match.incrementCardsPlayed();
                            // subtract the energy
                            int cost = selectedCard.getCost();
                            stats.energyUsed += cost;
                            statsRun.energyUsed += cost;
                            match.setEnergy(match.getEnergy() - cost);
                        }
                    }
                    else if (!field.getPlayerFieldCard(buttonIndex).isNull()) {
                        // if a card exists in the current slot, sacrifice and gain energy for sacrificing
                        Card s = field.sacrifice(buttonIndex);
                        if (s.getSelect()){
                            match.setEnergy(match.getEnergy() + s.getCost());
                            discard.push_back(s);
                            match.incrementSacrifice();
                        }
                        else {
                            field.clearSelected();
                            field.setSelectedIndex(buttonIndex);
                        }
                    }
                    else {
                        field.clearSelected();
                    }
                }
                else if (buttonType == ButtonType::END_TURN) {
                    vector<Card> playerKilled;
                    match.runCombat(field, playerKilled);
                    for (const Card& k : playerKilled) {
                        if (k.getEnhancement() != Enhancement::Glass) discard.push_back(k);
                    }
                    enemy.placeQueueCards(field);
                    match.setEnergy(match.getEnergy() + player.getEnergyPerRound() + field.diamondCount());
                    match.addCardsLost(static_cast<int>(playerKilled.size()));
                    WinLoseState result = match.getWinLoseState();
                    field.clearSelected();
                    if (result != WinLoseState::None) {
                        // get gold count
                        int numGold = field.goldCount();
                        // return cards to the deck
                        vector<Card> returning = field.clear();
                        vector<Card> hand = match.getHand();
                        returning.insert(returning.end(), hand.begin(), hand.end());
                        returning.insert(returning.end(), discard.begin(), discard.end());
                        for (Card& r : returning) {
                            r.resetHealth();
                            player.getDeck().add(r);
                        }
                        // change stats
                        stats.cardsPlayed += match.getCardsPlayed();
                        statsRun.cardsPlayed += match.getCardsPlayed();
                        stats.cardsSacrificed += match.getSacrifices();
                        statsRun.cardsSacrificed += match.getSacrifices();
                        stats.damDealt += match.getDamDealt();
                        statsRun.damDealt += match.getDamDealt();
                        stats.damTaken += match.getDamTaken();
                        statsRun.damTaken += match.getDamTaken();

                        if (result == WinLoseState::Win) {
                            stats.wins++;
                            statsRun.wins++;
                            player.addCoins(match.calculateReward(numGold));
                            payoutSave = match.getPayoutBreakdown();
                            gui.goToWinScreen(payoutSave, player.getMatchNumber());
                            // FEHImage background;
                            // background.Open("img/menu_match_win.png");
                            // background.Draw(0, 0);
                            // background.Close();
                            gameState = gui.getGameState();
                        } else {
                            stats.losses++;
                            statsRun.losses++;
                            field.clear();
                            gui.goToLoseScreen(statsRun, player.getMatchNumber());
                            if (printDeckAtEndOfRun){player.getDeck().printDeck();}
                            // FEHImage background;
                            // background.Open("img/menu_match_defeat.png");
                            // background.Draw(0, 0);
                            // background.Close();
                            gameState = gui.getGameState();
                        }
                        saveStats(stats);
                        break;
                    }
                    if (!(player.getDeck().isEmpty())){
                        match.appendHand({player.getDeck().drawHand(1)});
                    }
                    match.setRoundNumber(match.getRoundNumber()+1);
                }
                // Set card to null
                selectedCard = Card();
                // check if click occured on a card in hand
                if (buttonType == ButtonType::HAND){
                    // Check to see if we're selecting a spot that isn't part of the hand
                    field.clearSelected();
                    if ((match.getHand().size()) > buttonIndex) {
                        selectedCard = match.getHand().at(buttonIndex);
                        match.highlightCard(buttonIndex);
                        cardIndex = buttonIndex;
                    }
                }
            }
        }

        // -------------- WIN SCREEN ------------------
        if (gameState == GameState::WIN_SCREEN) {
            LCD.Update();
            gui.loadDataIntoGui(stats);
            waitForButtonPress(gui);
        }
        if (gameState == GameState::LOSE_SCREEN) {
            LCD.Update();
            gui.loadDataIntoGui(stats);
            waitForButtonPress(gui);
        }

        // -------------- SHOP ------------------
        if (gameState == GameState::SHOP || gameState == GameState::PACK) {
            // printf("shop\n");
            Shop shop(player.getMatchNumber(), player.getUpgradePurchaseCount());
            ShopItemType itemType;
            while (gameState == GameState::SHOP || gameState == GameState::PACK)
            {
                // if (gameState == GameState::SHOP) {printf("===SHOPP==\n");}
                // else if(gameState == GameState::PACK) {printf("===PACKK==\n");}
                // else {printf("SOMETHING IS WRONG!!\n");}

                shop.renderShop(player, gui.getGameState(), itemType);
                bool wasInPack = (gui.getGameState() == GameState::PACK);
                waitForButtonPress(gui);
                if (!(gameState == GameState::SHOP || gameState == GameState::PACK)) break;
                
                // was in pack but no longer
                if (wasInPack && gameState == GameState::SHOP) {
                    shop.closePack();

                // still in pack
                } else if (wasInPack) {
                    bool packDone = false;
                    // if in card pack
                    if (itemType == ShopItemType::CardPack) {
                        // and a card in the slot was selected
                        if (buttonType == ButtonType::PACK_SLOT) {
                            // pick that card
                            packDone = shop.chooseCard(buttonIndex, player);
                        }
                    // if it was an upgrade pack
                    } else if (itemType == ShopItemType::UpgradePack) {
                        // check to see what slot was selected
                        if (buttonType == ButtonType::PACK_SLOT) {
                            // pick the upgrade and store it
                            shop.selectUpgrade(buttonIndex);
                        } else if (buttonType == ButtonType::HAND) {
                            // if a card was selected, apply the upgrade to the card
                            packDone = shop.applyToCard(buttonIndex);
                            shop.renderShop(player, gui.getGameState(), itemType);
                            Sleep(1.0);
                        }
                    }
                    // if successful selecteion, close the pack
                    if (packDone) {
                        shop.closePack();
                        gui.returnToShop();
                        gameState = gui.getGameState();
                    }
                } else if (buttonType == ButtonType::SHOP_SLOT) {
                    // printf("buy\n");
                    if (shop.buy(buttonIndex, player) && (shop.getItems().at(buttonIndex).type == ShopItemType::CardPack ||shop.getItems().at(buttonIndex).type == ShopItemType::UpgradePack))
                    {
                        gui.setGameState(GameState::PACK);
                        // printf("packstate\n");
                    } else {
                        gui.setGameState(GameState::SHOP);
                        // printf("shopstate\n");
                    }
                    itemType = shop.getItems().at(buttonIndex).type;
                } else if (buttonType == ButtonType::RE_ROLL) {
                    // printf("reroll\n");
                    shop.reroll(player);
                }
            }
        }
    }
}


// FILE SAVING / LOADING
FileData loadStats(const std::string& path) {
    FileData d = {0, 0, 0, 0, 0, 0, 0};
    std::ifstream in(path);
    if (!in) return d; // return default if no file yet

    std::string name;
    int value;
    while (in >> name >> value) {
        if (name == "wins") d.wins = value;
        else if (name == "losses") d.losses = value;
        else if (name == "damDealt") d.damDealt = value;
        else if (name == "damTaken") d.damTaken = value;
        else if (name == "energyUsed") d.energyUsed = value;
        else if (name == "cardsPlayed") d.cardsPlayed = value;
        else if (name == "cardsSacrificed") d.cardsSacrificed = value;
    }
    return d;
}

void saveStats(const FileData& d, const std::string& path) {
    std::ofstream out(path);   // overwrites the old file
    out << "wins " << d.wins << "\n"
        << "losses " << d.losses << "\n"
        << "damDealt " << d.damDealt << "\n"
        << "damTaken " << d.damTaken << "\n"
        << "energyUsed " << d.energyUsed << "\n"
        << "cardsPlayed " << d.cardsPlayed << "\n"
        << "cardsSacrificed " << d.cardsSacrificed << "\n";
}