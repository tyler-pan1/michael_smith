#include "FEHLCD.h"
#include <FEHImages.h>
#include <FEHUtility.h>
#include <string>
#include "FEHKeyboard.h"

using namespace std;

int main()
{
    FEHImage plain, clubs, hearts, spades, diamonds, field, overlay;
    plain.Open("Images/plain.png");
    field.Open("Images/play_field.png");
    field.Draw(0, 0);
    Sleep(10.0);
    
    for (int i = 1; i<9; i++){
        string file = "Images/gui_" + to_string((i)) + ".png";
        const char* cstr = file.c_str();
        overlay.Open(cstr);
        field.Draw(0, 0);
        overlay.Draw(0, 0);
        LCD.Update();
        Sleep(5.0);
        overlay.Close();
        LCD.Clear();
    }    
    // clubs
    int counter = 1;
    while (counter < 40) {
        if (counter%13 == 1){
            clubs.Open("Images/ca.png");
        } else if (counter%13 == 11) {
            clubs.Open("Images/cj.png");
        } else if (counter%13 == 12) {
            clubs.Open("Images/cq.png");
        } else if (counter%13 == 0) {
            clubs.Open("Images/ck.png");
        } else {
            string file = "Images/c" + to_string((counter%13)) + ".png";
            const char* cstr = file.c_str();
            clubs.Open(cstr);
        }
        plain.Draw((counter-1)*8, 0);
        clubs.Draw((counter-1)*8, 0);
        Sleep(10);
        LCD.Update();
        counter ++;
        clubs.Close();
    }
    // hearts
    counter = 1;
    while (counter < 40) {
        if (counter%13 == 1){
            hearts.Open("Images/ha.png");
        } else if (counter%13 == 11) {
            hearts.Open("Images/hj.png");
        } else if (counter%13 == 12) {
            hearts.Open("Images/hq.png");
        } else if (counter%13 == 0) {
            hearts.Open("Images/hk.png");
        } else {
            string file = "Images/h" + to_string((counter%13)) + ".png";
            const char* cstr = file.c_str();
            hearts.Open(cstr);
        }
        plain.Draw((counter-1)*8, 30);
        hearts.Draw((counter-1)*8, 30);
        Sleep(10);
        LCD.Update();
        counter ++;
        hearts.Close();
    }

    
    // spades
    counter = 1;
    while (counter < 40) {
        if (counter%13 == 1){
            spades.Open("Images/sa.png");
        } else if (counter%13 == 11) {
            spades.Open("Images/sj.png");
        } else if (counter%13 == 12) {
            spades.Open("Images/sq.png");
        } else if (counter%13 == 0) {
            spades.Open("Images/sk.png");
        } else {
            string file = "Images/s" + to_string((counter%13)) + ".png";
            const char* cstr = file.c_str();
            spades.Open(cstr);
        }
        plain.Draw((counter-1)*8, 60);
        spades.Draw((counter-1)*8, 60);
        Sleep(20);
        LCD.Update();
        counter ++;
        spades.Close();
    }
    // diamonds
    counter = 1;
    while (counter < 40) {
        if (counter%13 == 1){
            diamonds.Open("Images/da.png");
        } else if (counter%13 == 11) {
            diamonds.Open("Images/dj.png");
        } else if (counter%13 == 12) {
            diamonds.Open("Images/dq.png");
        } else if (counter%13 == 0) {
            diamonds.Open("Images/dk.png");
        } else {
            string file = "Images/d" + to_string((counter%13)) + ".png";
            const char* cstr = file.c_str();
            diamonds.Open(cstr);
        }
        plain.Draw((counter-1)*8, 90);
        diamonds.Draw((counter-1)*8, 90);
        Sleep(20);
        LCD.Update();
        counter ++;
        diamonds.Close();
    }

    while (!Keyboard.areAnyPressed()) {
        Sleep(1);
    }
    return 0;
}