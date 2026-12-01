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
    field.Open("img/play_field.png");
    clubs.Open("img/c1.png");
    field.Draw(0, 0);
    
    float size = 2.0;
    for (float size=1.0; size>0.1; size -= 0.1){
    LCD.SetFontScale(size);
    int cardsleft = 0;
    int decksize = 90;
    const char* deckstring = (to_string(cardsleft) + "/" + to_string(decksize)).c_str();
    LCD.WriteAt(deckstring, 282-(strlen(deckstring)*2), 55);
    LCD.WriteLine(deckstring);
    }
    Sleep(10.0);


    

    
    // for (int i = 1; i<9; i++){
    //     string file = "img/gui_" + to_string((i)) + ".png";
    //     const char* cstr = file.c_str();
    //     overlay.Open(cstr);
    //     field.Draw(0, 0);
    //     overlay.Draw(0, 0);
    //     LCD.Update();
    //     Sleep(5.0);
    //     overlay.Close();
    //     LCD.Clear();
    // }    
    // // clubs
    // int counter = 1;
    // while (counter < 40) {
    //     if (counter%13 == 1){
    //         clubs.Open("img/ca.png");
    //     } else if (counter%13 == 11) {
    //         clubs.Open("img/cj.png");
    //     } else if (counter%13 == 12) {
    //         clubs.Open("img/cq.png");
    //     } else if (counter%13 == 0) {
    //         clubs.Open("img/ck.png");
    //     } else {
    //         string file = "img/c" + to_string((counter%13)) + ".png";
    //         const char* cstr = file.c_str();
    //         clubs.Open(cstr);
    //     }
    //     plain.Draw((counter-1)*8, 0);
    //     clubs.Draw((counter-1)*8, 0);
    //     Sleep(10);
    //     LCD.Update();
    //     counter ++;
    //     clubs.Close();
    // }
    // // hearts
    // counter = 1;
    // while (counter < 40) {
    //     if (counter%13 == 1){
    //         hearts.Open("img/ha.png");
    //     } else if (counter%13 == 11) {
    //         hearts.Open("img/hj.png");
    //     } else if (counter%13 == 12) {
    //         hearts.Open("img/hq.png");
    //     } else if (counter%13 == 0) {
    //         hearts.Open("img/hk.png");
    //     } else {
    //         string file = "img/h" + to_string((counter%13)) + ".png";
    //         const char* cstr = file.c_str();
    //         hearts.Open(cstr);
    //     }
    //     plain.Draw((counter-1)*8, 30);
    //     hearts.Draw((counter-1)*8, 30);
    //     Sleep(10);
    //     LCD.Update();
    //     counter ++;
    //     hearts.Close();
    // }

    
    // // spades
    // counter = 1;
    // while (counter < 40) {
    //     if (counter%13 == 1){
    //         spades.Open("img/sa.png");
    //     } else if (counter%13 == 11) {
    //         spades.Open("img/sj.png");
    //     } else if (counter%13 == 12) {
    //         spades.Open("img/sq.png");
    //     } else if (counter%13 == 0) {
    //         spades.Open("img/sk.png");
    //     } else {
    //         string file = "img/s" + to_string((counter%13)) + ".png";
    //         const char* cstr = file.c_str();
    //         spades.Open(cstr);
    //     }
    //     plain.Draw((counter-1)*8, 60);
    //     spades.Draw((counter-1)*8, 60);
    //     Sleep(20);
    //     LCD.Update();
    //     counter ++;
    //     spades.Close();
    // }
    // // diamonds
    // counter = 1;
    // while (counter < 40) {
    //     if (counter%13 == 1){
    //         diamonds.Open("img/da.png");
    //     } else if (counter%13 == 11) {
    //         diamonds.Open("img/dj.png");
    //     } else if (counter%13 == 12) {
    //         diamonds.Open("img/dq.png");
    //     } else if (counter%13 == 0) {
    //         diamonds.Open("img/dk.png");
    //     } else {
    //         string file = "img/d" + to_string((counter%13)) + ".png";
    //         const char* cstr = file.c_str();
    //         diamonds.Open(cstr);
    //     }
    //     plain.Draw((counter-1)*8, 90);
    //     diamonds.Draw((counter-1)*8, 90);
    //     Sleep(20);
    //     LCD.Update();
    //     counter ++;
    //     diamonds.Close();
    // }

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