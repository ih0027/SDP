#include <constants.h>
#include <Camera.h>
#include <FEHKeyboard.h>

using namespace std;

/**
 * @brief function in camera class that implements wasd and arrowkeys to move the gridpoint in the upper left
 * @author Isaac Hershorn
 */
void Camera::CameraPan()
{
    // TODO Add checking for moving camera off screen and adjust movement logic
    /*Takes the key input of a capital of lower case and moves the screen that way*/
    if (Keyboard.areAnyPressed({KEY_W, KEY_UP}))
    {
        yPix = yPix + (PanY * GRID_SIZE);
        yPix -= CamMovement;
        /* Make sure the camera can't pan off the screen */
        yPix = max(0, yPix);
        /* Convert to pixel and grid level movement */
        PanY = yPix / GRID_SIZE;
        yPix = yPix % GRID_SIZE;
    }
    if (Keyboard.areAnyPressed({KEY_S, KEY_DOWN}))
    {
        yPix += CamMovement;
        /* Prevent moving offscreen */
        yPix += min(0, (GRID_Y * GRID_SIZE) - (yPix + (GRID_SIZE * PanY)) - LCD_HEIGHT);
        /* Check for movement overflowing from pixel level to grid level */
        PanY += yPix / GRID_SIZE;
        yPix = yPix % GRID_SIZE;
    }
    if (Keyboard.areAnyPressed({KEY_A, KEY_LEFT}))
    {
        xPix = xPix + (PanX * GRID_SIZE);
        xPix -= CamMovement;
        /* Make sure the camera can't pan off the screen */
        xPix = max(0, xPix);
        /* Convert to pixel and grid level movement */
        PanX = xPix / GRID_SIZE;
        xPix = xPix % GRID_SIZE;
    }
    if (Keyboard.areAnyPressed({KEY_D, KEY_RIGHT}))
    {
        xPix += CamMovement;
        /* Prevent moving offscreen */
        xPix += min(0, (GRID_X * GRID_SIZE) - (xPix + (GRID_SIZE * PanX)) - LCD_WIDTH);
        /* Check for movement overflowing from pixel level to grid level */
        PanX += xPix / GRID_SIZE;
        xPix = xPix % GRID_SIZE;
    }
}