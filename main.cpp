#include "FEHLCD.h"
#include <FEHImages.h>
#include <FEHUtility.h>
#include <string>
#include "FEHKeyboard.h"

using namespace std;

int main()
{
    FEHImage plain, clubs, hearts, spades, diamonds, field, overlay;
    plain.Open("img/back_none.png");
    field.Open("img/menu_field.png");
    clubs.Open("img/c1.png");
    field.Draw(0, 0);
    
    float size = 1;
    LCD.SetFontScale(size);
    LCD.WriteLine("the quick brown fox jumps over the lazy dog");
    LCD.WriteLine("THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG");


    while (!Keyboard.areAnyPressed()) {
        float x_position, y_position;
        float x_trash, y_trash;
        /* Wait until the user touches the screen */
        while(!LCD.Touch(&x_position,&y_position)) {};
        /* Wait until the touch releases */
        while(LCD.Touch(&x_trash,&y_trash)) {};

        /* Print proper x and y coordinates to screen */
        LCD.Clear();
        field.Draw(0, 0);

        LCD.WriteLine("The screen was under pressure");
        LCD.Write("At x coordinate: ");
        LCD.WriteLine(x_position);
        LCD.Write("At y coordinate: ");
        LCD.WriteLine(y_position);
        plain.Draw(x_position, y_position);
        clubs.Draw(x_position, y_position);


    }
    return 0;
}