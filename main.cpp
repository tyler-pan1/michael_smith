#include "FEHLCD.h"
#include <FEHImages.h>
#include <GUI.h>
#include <Button.h>
#include "FEHKeyboard.h"
#include "Card.h"
#include "Match.h"
#include "Field.h"
#include "Player.h"
#include "Enemy.h"

using namespace std;

int main()
{
    FEHImage mainMenuImage;

    Gui Gui;
    Match Match;
    Field Field;
    Card selectedCard;
    Player player;

    int cardIndex;
    int buttonIndex;
    int buttonType;
    mainMenuImage.Open("img/menu_main.png");
    // initialize on main menu.
    Gui.setGameState(GameState::MAIN_MENU);
    
    LCD.Clear();
    mainMenuImage.Draw(0, 0);
    // Sleep(2.0);
    Card c = Card(9, Suit::Spades, Enhancement::None);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    c = Card(11, Suit::Spades, Enhancement::None);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    player.getDeck().add(c);
    Match.setHand(player.getDeck().drawHand(player.getHandSize()));

    Match.setEnergy(player.getStartingEnergy());
    
    // while (!Keyboard.areAnyPressed()) {
    while (true) {
        float x_position, y_position;
        float x_trash, y_trash;
        /* Wait until the user touches the screen */
        while(!LCD.Touch(&x_position,&y_position) && !Keyboard.areAnyPressed()) {};
        /* Wait until the touch releases */
        while(LCD.Touch(&x_trash,&y_trash) && !Keyboard.areAnyPressed()) {};
        ButtonPress buttonPressed = Gui.checkForUpdates(x_position, y_position);
        buttonIndex = buttonPressed.index;
        buttonType = buttonPressed.type;
        GameState gameState = Gui.getGameState();
        if (gameState == GameState::QUIT){
            return(0);
        }
        if (gameState == GameState::MAIN_MENU) {Field.clear();}
        if (gameState == GameState::MATCH) {

            Enemy enemy(player.getMatchNumber());
            enemy.placeStartingCards(Field);
            enemy.placeQueueCards(Field);
            Match.render();

            // Check to see if a field-slot was selected
            if (buttonType == ButtonType::FIELD_SLOT)
            {
                // We know that a field slot was selected so we
                // check to see if we have an actively selected card
                if (!selectedCard.isNull())
                {
                    // Make sure we have enough energy
                    //check to see if the field card slot is empty
                    // if it's empty, do one final check to see if our selected index is actually part of our hand.
                    if (selectedCard.getCost() <= Match.getEnergy() && Field.getPlayerFieldCard(buttonIndex).isNull() && (Match.getHand().size()) > cardIndex) {
                        // play the card to the field
                        Field.setPlayerFieldCard(buttonIndex, Match.popCard(cardIndex));
                        // subtract the energy 
                        Match.setEnergy(Match.getEnergy() - selectedCard.getCost());
                    }
                }
                else if (!Field.getPlayerFieldCard(buttonIndex).isNull())
                {
                    // if a card exists in the current slot, sacrifice and gain energy for sacrificing
                    Match.setEnergy(Match.getEnergy() + Field.sacrifice(buttonIndex).getCost());
                }
            }
            Match.render();
            Field.renderField();

            while (gameState == GameState::MATCH)
            // Set card to null
            selectedCard = Card();
            // check if click occured on a card in hand
            if (buttonType == ButtonType::HAND){
                // Check to see if we're selecting a spot that isn't part of the hand
                if ((Match.getHand().size()) > buttonIndex) {
                    selectedCard = Match.getHand().at(buttonIndex);
                    cardIndex = buttonIndex;
                }
            }
        }
        
        // Debugging code
        /*
        if (gameState == GameState::MAIN_MENU)
        {
            LCD.WriteLine("MAIN MENU");
        }
        else if (gameState == GameState::STATS)
        {
            LCD.WriteLine("STATS");
        }
        else if (gameState == GameState::TUTORIAL)
        {
            LCD.WriteLine("TUTORIAL");
        }p
        else if (gameState == GameState::MATCH)
        {
            LCD.WriteLine("MATCH");
        }
        else if (gameState == GameState::SHOP)
        {
            LCD.WriteLine("SHOP");
        }
        else if (gameState == GameState::QUIT)
        {
            LCD.WriteLine("QUIT");
        }
        else 
        {
            LCD.WriteLine("OTHER");
        }
        */
    }
    return 0;
}