#include "FEHLCD.h"
#include <FEHImages.h>

int main()
{
    FEHImage diplomacy;
    diplomacy.Open("Images/card_spritesheet.png");
    diplomacy.Draw(0, 0);
    while (1) {

        LCD.Update();
        // Never end
    }
    return 0;
}