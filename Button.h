#ifndef BUTTON_H
#define BUTTON_H
#include <vector>

// ButtonType enum holds all possible button types. 
// NONE is returned when the click hit no button.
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

/*
ButtonCoords (struct)
Stores the coordinates of a rectangular button hitbox.
Coordinates:
    (x1, y1): top-left corner
    (x2, y2): bottom-right corner
Used to determine whether a user click falls within a button's hitbox.
*/
struct ButtonCoords {
    int x1;
    int y1;
    int x2;
    int y2;
};

/*
ButtonPress (struct)
Stores the result of a button press.

type: The type of button that was pressed. NONE if no button was found.
index: The associated index of the button, used for identifying individual
        cards or slots. Defaults to -1 when no index is associated.
*/
struct ButtonPress {
    ButtonType type;
    int index;
};

/*
Button (class)
Author: Joshua H

Button class. It stores information about the button type, rectangular coordinates, 
and, if there is an index, the associated index number for every button.

It allows buttons to be created and (de)activated depending on the current game-state.

Not only is it used for GUI buttons, but for any form of click-detection, such as
hand-cards, shop slots, and pack-slots utilizing the index number. 

The getPressed() function is the main function that determines if a mouse click
occured on a button.

Sources:
    None
*/
class Button {
public:
    // Default constructor. Initializes an empty collection of buttons
    Button();
    
    /*
    Registers a new button by adding its type, coordinates, and optional index to the 
    internal button vector.

    Parameters:
        type: The ButtonType associated with the button.
        coords: The rectangular hitbox of the button.
        index: Optional index identifying a specific card or slot.
               Defaults to -1 when no index is specified.

    Ensures:
        A new button entry is added to buttons_.
        The entry contains the specified type, coordinates, and index.
    */
    void createButton(ButtonType type, const ButtonCoords& coords, int index = -1);


    
    /*
    Checks whether a click falls within a registered button's hitbox.

    Parameters:
        clickX: X-coordinate of the mouse click.
        clickY: Y-coordinate of the mouse click.

    Returns:
        A ButtonPress struct containing the type and index of the first matching 
        button in buttons_.
        If no index is found or initialized, index = -1
        If no button is found, returns {NONE, -1} (button type NONE with an index of -1).
    */
    ButtonPress getPressed(int clickX, int clickY);

private:
    /*
    Entry (struct)

    Stores the button type, coordinates, and (optional) index associated with
    that button.
    */
    struct Entry {
        ButtonType type;
        ButtonCoords coords;
        int index;
    };

    // the vector that contains all buttons
    std::vector<Entry> buttons_;

    
    /*
    Checks whether a click was in the bounds of a button

    Parameters:
        coords: Coordinates defining the button's rectangular hitbox.
        clickX: X-coordinate of the user's click.
        clickY: Y-coordinate of the user's click.

    Returns:
        true if the click is inside the button's hitbox, false otherwise.
    */
    static bool onAButton(const ButtonCoords& coords, int clickX, int clickY);
};

#endif
