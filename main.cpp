#include "FEHLCD.h"
#include <FEHImages.h>

int main()
{
    FEHImage plain, as;
    plain.Open("Images/plain.png");
    plain.Draw(0, 0);
    as.Open("Images/as.png");
    as.Draw(0, 0);
    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}