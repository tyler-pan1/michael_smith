#include "Button.h"

Button::Button(){}

bool Button::onAButton(const ButtonCoords& coordinates, int clickX, int clickY) {
    // just check to see if it's in the bounds of a button
    return (clickX >= coordinates.x1 && clickX <= coordinates.x2 && clickY >= coordinates.y1 && clickY <= coordinates.y2);
}

void Button::createButton(ButtonType type, const ButtonCoords& coords) {
    // adds the button to the end of the vector
    buttons_.push_back({type, coords});
}

void Button::clearButtons() {
    // clears the vector
    buttons_.clear();
}

ButtonType Button::getPressed(int clickX, int clickY) {
    // iterate through all buttons
    for (const Entry& button : buttons_) {
        // check to see if the click occurred on a button
        if (onAButton(button.coords, clickX, clickY)) {
            // if so, return the associated type
            return button.type;
        }
    }
    // if no button was selected, return NONE
    return ButtonType::NONE;
} // end of namespace