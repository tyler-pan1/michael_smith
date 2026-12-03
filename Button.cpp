#include "Button.h"

Button::Button(){}

bool Button::onAButton(const ButtonCoords& coordinates, int clickX, int clickY) {
    // just check to see if it's in the bounds of a button
    return (clickX >= coordinates.x1 && clickX <= coordinates.x2 && clickY >= coordinates.y1 && clickY <= coordinates.y2);
}

void Button::createButton(ButtonType type, const ButtonCoords& coords, int index) {
    // adds the button to the end of the vector
    buttons_.push_back({type, coords, index});
}

void Button::clearButtons() {
    // clears the vector
    buttons_.clear();
}

ButtonPress Button::getPressed(int clickX, int clickY) {
    // iterate through all buttons
    for (const Entry& button : buttons_) {
        // check to see if the click occurred on a button
        if (onAButton(button.coords, clickX, clickY)) {
            // if so, return the associated type and index
            return {button.type, button.index};
        }
    }
    // if no button was selected, return NONE and an index of -1
    return {ButtonType::NONE, -1};
} // end of namespace