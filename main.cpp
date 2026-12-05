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
            return(0);
        }

        // -------------- MAIN MENU ------------------
        if (gameState == GameState::MAIN_MENU || gameState == GameState::TUTORIAL || gameState == GameState::STATS) {
            waitForButtonPress(gui);
        }
        
        // -------------- MATCH ------------------
        if (gameState == GameState::MATCH) {
            Match match = Match(player.getStartingEnergy());
            match.setHand(player.getDeck().drawHand(player.getHandSize() + 6));
            Field field;
            Enemy enemy(player.getMatchNumber());
            enemy.placeStartingCards(field);
            enemy.placeQueueCards(field);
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
                            match.setEnergy(match.getEnergy() - selectedCard.getCost());
                        }
                    }
                    else if (!field.getPlayerFieldCard(buttonIndex).isNull()) {
                        // if a card exists in the current slot, sacrifice and gain energy for sacrificing
                        match.setEnergy(match.getEnergy() + field.sacrifice(buttonIndex).getCost());
                        match.incrementSacrifice();
                    }
                }
                else if (buttonType == ButtonType::END_TURN) {
                    vector<Card> playerKilled;
                    match.runCombat(field, playerKilled);
                    enemy.placeQueueCards(field);
                    match.setEnergy(match.getEnergy() + player.getEnergyPerRound());
                    match.setCardsLost(static_cast<int>(playerKilled.size()));
                    if (match.getWinLoseState() != WinLoseState::None) {
                        printf("you won or lost");
                        player.addCoins(match.calculateReward());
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

        // -------------- STATS ------------------
        if (gameState == GameState::STATS) {
            // TODO
        }

        // -------------- TUTORIAL ------------------
        if (gameState == GameState::TUTORIAL) {
            // TODO
        }

        // -------------- SHOP ------------------
        if (gameState == GameState::SHOP) {
            // TODO
        }

        // -------------- CREDITS ------------------
        if (gameState == GameState::CREDITS) {
            // TODO
        }
    }
}