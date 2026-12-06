#include "FEHLCD.h"
#include <FEHImages.h>
#include <GUI.h>
#include <Button.h>
#include "Card.h"
#include "Match.h"
#include "Field.h"
#include "Player.h"
#include "Enemy.h"

using namespace std;

GameState gameState;
int buttonIndex;
int buttonType;

// MAKE SURE TO RENDER THE CURRENT SCREEN BEFORE CALLING THIS FUNCTION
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

int main()
{
    FEHImage mainMenuImage;

    PayoutBreakdown payoutSave;
    Gui gui;
    Card selectedCard;
    Player player;

    int cardIndex;
    mainMenuImage.Open("img/menu_main.png");
    // initialize on main menu.
    gui.setGameState(GameState::MAIN_MENU);
    
    LCD.Clear();
    mainMenuImage.Draw(0, 0);
    // Sleep(2.0);
    Card c = Card(9, Suit::Diamonds, Enhancement::Stone);
    player.getDeck().add(c);
    c = Card(11, Suit::Spades, Enhancement::Gold);
    player.getDeck().add(c);

    
    // while (!Keyboard.areAnyPressed()) {
    while (true) {
        // -------------- QUIT ------------------
        if (gameState == GameState::QUIT){
            printf("quit");
            return(0);
        }

        // -------------- MAIN MENU/TUTORIAL/STATS ------------------
        if (gameState == GameState::MAIN_MENU || gameState == GameState::TUTORIAL || gameState == GameState::STATS || gameState == GameState::CREDITS) {
            waitForButtonPress(gui);
        }
        
        // -------------- MATCH ------------------
        if (gameState == GameState::MATCH) {
            Match match = Match(player.getStartingEnergy());
            match.setHand(player.getDeck().drawHand(player.getHandSize()));
            Field field;
            vector<Card> discard;
            Enemy enemy(player.getMatchNumber());
            enemy.placeStartingCards(field);
            enemy.placeQueueCards(field);
            while (gameState == GameState::MATCH)
            {
                printf(std::to_string(player.getDeck().size()).c_str());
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
                            match.setEnergy(match.getEnergy() - selectedCard.getCost());
                        }
                    }
                    else if (!field.getPlayerFieldCard(buttonIndex).isNull()) {
                        // if a card exists in the current slot, sacrifice and gain energy for sacrificing
                        Card s = field.sacrifice(buttonIndex);
                        match.setEnergy(match.getEnergy() + s.getCost());
                        discard.push_back(s);
                        match.incrementSacrifice();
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
                    if (result != WinLoseState::None) {
                        // return cards to the deck
                        vector<Card> returning = field.clear();
                        vector<Card> hand = match.getHand();
                        returning.insert(returning.end(), hand.begin(), hand.end());
                        returning.insert(returning.end(), discard.begin(), discard.end());
                        for (Card& r : returning) {
                            r.resetHealth();
                            player.getDeck().add(r);
                        }
                        
                        if (result == WinLoseState::Win) {
                            player.addCoins(match.calculateReward());
                            payoutSave = match.getPayoutBreakdown();
                            gui.setGameState(GameState::WIN_SCREEN);
                            gameState = GameState::WIN_SCREEN;
                        } else {
                            player = Player();   // new run
                            gui.setGameState(GameState::MAIN_MENU);
                            gameState = GameState::MAIN_MENU;
                        }
                        
                        break;
                    }
                    if (!(player.getDeck().isEmpty())){
                        match.appendHand({player.getDeck().drawHand(1)});
                    }
                }

                // Set card to null
                selectedCard = Card();
                // check if click occured on a card in hand
                if (buttonType == ButtonType::HAND){
                    // Check to see if we're selecting a spot that isn't part of the hand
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
            // TODO:
            // use new win screen class?
            // to get stats, use the struct named payoutSave
            printf("win");
            return 0;
        }

        // -------------- SHOP ------------------
        if (gameState == GameState::SHOP) {
            // TODO
            printf("shop");
            return 0;
        }
    }
}