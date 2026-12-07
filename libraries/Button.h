#pragma once

/**
 * @brief Class to create buttons for menus
 * @author Isaac Hershhorn
 * Written to allow buttons to be easily created and used
 */
class Button
{
private:
    // The color of the button and the text
    unsigned int buttonColor, textColor, borderColor;
    // The text for the button to display
    char text[40];
    // Parameters that store button position and dimensions
    int x, y, width, height;
    // Stores whether the button is filled in
    bool fill;
    // Stores the last time of the last time the button was pressed for debounce
    float lastPressedTime = 0;
    // Stores whether the utton should have debounce
    bool doDebounce;
    // Stores whether the button was pressed the last cycle so that a button cannot be pressed consecutively
    bool lastPressed;

public:
    Button(int x, int y, int width, int height, unsigned int buttonColor, char text[], unsigned int textColor, bool fill, unsigned int borderColor = 0xabcfff, bool doDebounce = true);
    bool isPressed(bool allowSingleClickRepeat = false, bool refresh = false);
    void render();
    void setPosition(int x, int y);
    void setDimensions(int width, int height);
    void setColor(unsigned int color);
};