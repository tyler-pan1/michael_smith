#include "FEHLCD.h"
#include <FEHImages.h>
#include <GUI.h>
#include <Button.h>
#include "FEHKeyboard.h"
#include "Card.h"
#include "Match.h"
#include "Deck.h"
#include "Field.h"

using namespace std;

int main()
{
    FEHImage mainMenuImage;

    Gui Gui;
    Match Match;
    Field Field;
    Card selectedCard;

    int cardIndex;
    int buttonType;
    mainMenuImage.Open("img/menu_main.png");
    // initialize on main menu.
    Gui.setGameState(GameState::MAIN_MENU);
    
    LCD.Clear();
    mainMenuImage.Draw(0, 0);
    // Sleep(2.0);
    Deck Deck;
    Card c = Card(11, Suit::Clubs, Enhancement::Glass);
    Deck.add(c);
    Deck.add(c);
    Deck.add(c);
    Deck.add(c);
    Deck.add(c);
    Match.setHand(Deck.drawHand(17));
    
    while (!Keyboard.areAnyPressed()) {
        float x_position, y_position;
        float x_trash, y_trash;
        /* Wait until the user touches the screen */
        while(!LCD.Touch(&x_position,&y_position) && !Keyboard.areAnyPressed()) {};
        /* Wait until the touch releases */
        while(LCD.Touch(&x_trash,&y_trash) && !Keyboard.areAnyPressed()) {};
        ButtonPress buttonPressed = Gui.checkForUpdates(x_position, y_position);
        cardIndex = buttonPressed.index;
        buttonType = buttonPressed.type;
        GameState gameState = Gui.getGameState();
        if (gameState == GameState::QUIT){
            return(0);
        }
        if (gameState == GameState::MAIN_MENU) {Field.clear();}
        if (gameState == GameState::MATCH) {
            
            Match.render();

            // Check to see if a field-slot was selected
            if (buttonType == 10){
                // check to see if a card exists in the current slot AND we actually have a card that's selected
                if (Field.getPlayerFieldCard(cardIndex).isNull())
                {
                    if (!selectedCard.isNull()){
                        // if it's empty, set the card to that slot;
                        Field.setPlayerFieldCard(cardIndex, selectedCard);
                    }
                } else {
                    Field.sacrifice(cardIndex);
                }
            }
            Field.renderField();

            // Set card to null
            selectedCard = Card();
            // check if click occured on a card in hand
            if (buttonType == 9){
                // Check to see if we're selecting a spot that isn't part of the hand
                if ((Match.getHand().size())-1 >= cardIndex) {
                    selectedCard = Match.getHand().at(cardIndex);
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