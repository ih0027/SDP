#include <Button.h>
#include <string.h>
#include <constants.h>
#include <FEHUtility.h>
#include <FEHLCD.h>

/**
 * @brief Creates a button
 * @param x The x pixel position of the button
 * @param y The y pixel position of the button
 * @param width The width in pixels of the button
 * @param height The height in pixels of the button
 * @param buttonColor The color of the button
 * @param text The text contents of the button
 * @param textColor The color of the text
 * @param fill Whether to fill the button in when rendering
 * @param borderColor The color of the button's border. The same as the color of the button by default.
 * @param doDebounce Whether to have debounce on the button
 * @return A new button
 * @author Isaac Hershhorn
 * Written to allow buttons to be easily created
 */
Button::Button(int x, int y, int width, int height, unsigned int buttonColor, char text[], unsigned int textColor, bool fill, unsigned int borderColor, bool doDebounce)
{
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
    this->buttonColor = buttonColor;
    strcpy(this->text, text);
    this->textColor = textColor;
    this->fill = fill;
    this->doDebounce = doDebounce;
    if (borderColor != 0xabcfff)
    {
        this->borderColor = borderColor;
    }
    else
    {
        this->borderColor = buttonColor;
    }
}

/**
 * @brief Returns if the button is currently clicked
 * @param refresh Whether to refresh the screen when checking
 * @return Whether the button is clicked
 * @author Isaac Hershhorn
 * Written to allow buttons to easily check if they are clicked
 */
bool Button::isPressed(bool allowSingleClickRepeat, bool refresh)
{
    // Update the screen if requested
    if (refresh)
    {
        screenTouched = LCD.Touch(&mouseX, &mouseY);
    }
    // Check for debounce
    if (doDebounce && TimeNow() - lastPressedTime < BUTTON_DEBOUNCE)
    {
        return false;
    }
    if (screenTouched)
    {
        // Check if the user is still holding down the mouse after pressing the button and whether that should be allowed to be a new press
        if (!allowSingleClickRepeat && lastPressed)
        {
            return false;
        }
        if (mouseX > x && mouseX < x + width && mouseY > y && mouseY < y + height)
        {
            lastPressedTime = TimeNow();
            lastPressed = true;
            return true;
        }
    }
    lastPressed = false;
    return false;
}

/**
 * @brief Draws the button to the screen buffer
 * @author Isaac Hershhorn
 * Written to allow buttons to be easily rendered
 */
void Button::render()
{
    LCD.SetFontColor(buttonColor);
    if (fill)
    {
        LCD.FillRectangle(x, y, width, height);
    }
    LCD.SetFontColor(borderColor);
    LCD.DrawRectangle(x, y, width, height);
    LCD.SetFontColor(textColor);
    LCD.WriteAt(text, x, y);
}

/**
 * @brief Sets the x and y of the button
 * @param x The new x position
 * @param y The new y position
 * @author Isaac Hershhorn
 * Written to allow the position of buttons to be easily set
 */
void Button::setPosition(int x, int y)
{
    this->x = x;
    this->y = y;
}

/**
 * @brief Sets the width and height of the button
 * @param width The new width of the button
 * @param height The new height of the button
 * @author Isaac Hershhorn
 * Written to allow the dimensions of buttons to be easily set
 */
void Button::setDimensions(int width, int height)
{
    this->width = width;
    this->height = height;
}

/**
 * @brief Changes the color of the button
 * @param color The new color 
 * @author Isaac Hershhorn
 * Written to allow the color of buttons to be changed for the objective menu
 */
void Button::setColor(unsigned int color){
    this->buttonColor = color;
}