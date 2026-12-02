#include "FEHLCD.h"
#include <FEHImages.h>
#include <GUI.h>
#include <Button.h>
#include <FEHUtility.h>
#include <string>
#include "FEHKeyboard.h"
#include "Card.h"

using namespace std;

int main()
{
    FEHImage mainMenuImage;

    Gui Gui;
    mainMenuImage.Open("img/menu_main.png");
    // initialize on main menu.
    Gui.setGameState(GameState::MAIN_MENU);
    
    LCD.Clear();
    mainMenuImage.Draw(0, 0);
    // Sleep(2.0);
    
    while (!Keyboard.areAnyPressed()) {
        float x_position, y_position;
        float x_trash, y_trash;
        /* Wait until the user touches the screen */
        while(!LCD.Touch(&x_position,&y_position) && !Keyboard.areAnyPressed()) {};
        /* Wait until the touch releases */
        while(LCD.Touch(&x_trash,&y_trash) && !Keyboard.areAnyPressed()) {};
        ButtonType buttonTypePressed = Gui.checkForUpdates(x_position, y_position);
        LCD.Write(buttonTypePressed);
        GameState gameState = Gui.getGameState();
        if (gameState == GameState::QUIT){
            return(0);
        }
        if (gameState == GameState::MATCH) {
            Card c = Card(11, Suit::Clubs, Enhancement::Glass);
            c.draw(120, 200);
        }
        
        // Debugging code
        /*
        LCD.Write(buttonTypePressed);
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
        }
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