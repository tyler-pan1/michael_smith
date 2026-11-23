#include "FEHLCD.h"
#include <FEHImages.h>
#include <FEHUtility.h>
#include <string>


int main()
{
    FEHImage plain, clubs, hearts, spades, diamonds;
    plain.Open("Images/plain.png");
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
            std::string file = "Images/c" + std::to_string((counter%13)) + ".png";
            const char* cstr = file.c_str();
            clubs.Open(cstr);
        }
        plain.Draw((counter-1)*8, 0);
        clubs.Draw((counter-1)*8, 0);
        Sleep(20);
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
            std::string file = "Images/h" + std::to_string((counter%13)) + ".png";
            const char* cstr = file.c_str();
            hearts.Open(cstr);
        }
        plain.Draw((counter-1)*8, 30);
        hearts.Draw((counter-1)*8, 30);
        Sleep(20);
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
            std::string file = "Images/s" + std::to_string((counter%13)) + ".png";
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
            std::string file = "Images/d" + std::to_string((counter%13)) + ".png";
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

    while (counter < 10000) {
        Sleep(1);
        counter ++;
    }
    return 0;
}