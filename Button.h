#ifndef BUTTON_H
#define BUTTON_H
#include <vector>

// All possible button types. NONE is returned when the click hit no button.
enum ButtonType {
    NONE,
    MAIN_MENU,
    MATCH,
    STATS,
    TUTORIAL,
    TUTORIAL_NEXT,
    END_TURN,
    CREDITS,
    HAND,
    FIELD_SLOT,
    QUIT,
    ENTER_SHOP,
    SHOP_SLOT,
    PACK_SLOT,
    RE_ROLL,
    SHOP_DONE,
    WIN_CONTINUE,
    LEAVE_SHOP
};

// Rectangular button area. (x1, y2) is the top-left corner.
struct ButtonCoords {
    int x1;
    int y1;
    int x2;
    int y2;
};

// index defaults to -1 if not specefied. Used in card/hand selection
struct ButtonPress {
    ButtonType type;
    int index;
};

class Button {
public:
    // no parameters
    Button();

    // add a new button to the vector that contains all buttons
    // includes an index so that we can treat cards in hand as button. If no index specefied, then it defaults to -1
    void createButton(ButtonType type, const ButtonCoords& coords, int index = -1);

    // clear the vector of buttons. Used for buttons with the same name but different positions/screens
    // e.g. the "return to menu" button might be in a different location in the stats screen vs the shop screen
    void clearButtons();

    // takes the mouse location and returns the type of the button at that location or NONE if no button was found at that location.
    ButtonPress getPressed(int clickX, int clickY);

private:
    // the struct of a button entry
    struct Entry {
        ButtonType type;
        ButtonCoords coords;
        int index;
    };

    // the vector that contains all buttons
    std::vector<Entry> buttons_;

    // checks to see if the mouse click was on a button
    static bool onAButton(const ButtonCoords& coords, int clickX, int clickY);
};

#endif
