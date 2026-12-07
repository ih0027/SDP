#include <Sprite.h>

using namespace std;

/**
 * @brief Rotates a sprite
 * @param set The rotation to set the sprite to. If left blank the sprites rotates once counter clockwise
 * @author Isaac Hershhorn 
 * Written to allow sprites to be easily rotated
 */
void Sprite::rotate(int set)
{
    switch (set)
    {
    case 1:
        imageIndex = 0;
        break;
    case 2:
        imageIndex = 2;
        break;
    case 3:
        imageIndex = 4;
        break;
    case 4:
        imageIndex = 6;
        break;
    default:
        imageIndex++;
        imageIndex++;
        if (imageIndex > 7)
        {
            imageIndex = 0;
        }
    }
}

/**
 * @brief Displays a preview of the sprite at the mouse position
 * @param cam The current camera
 * @author Isaac Hershhorn
 * Written to allow sprites to be easily previewed
 */
void Sprite::preview(Camera cam)
{
    /* Calculate the grid position of the cursor */
    int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
    xPos = xPos / GRID_SIZE;
    int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
    yPos = yPos / GRID_SIZE;

    /* Display the preview */
    imageIndex++;
    setPose(xPos, yPos);
    render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
    imageIndex--;
}

/**
 * @brief Places a sprite at the mouse's current position
 * @param cam The current camera
 * @param world The world array
 * @author Isaac Hershhorn
 * Written to allow sprites to be easily placed
 */
void Sprite::place(Camera cam, Sprite *world[GRID_X][GRID_Y])
{
    /* Calculate the grid position of the cursor */
    int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
    xPos = xPos / GRID_SIZE;
    int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
    yPos = yPos / GRID_SIZE;

    /* Place current sprite at those grid coordinates */
    world[xPos][yPos] = this;
}

/**
 * @brief A function to be used in constructors of sprite based classes to add images to the images array
 * @param images The images to be added to the object's images array
 * @param imageCount The number of images in the passed in images array
 * @author Isaac Hershhorn
 * Written to make writing constructors for daughter classes simpler
 */
void Sprite::addImages(FEHImage *images[], int imageCount)
{
    /* Add passed in images to the sprite's image array up to the max number of stored images */
    for (int i = 0; i < min(SPRITE_MAX_IMAGES, imageCount); i++)
    {
        this->images[i] = images[i];
    }
}

/**
 * @brief Sets the position of the sprite
 * @param position The new position of the sprite
 * @author Isaac Hershhorn
 * Written to allow the position of a sprite to be easily set
 */
void Sprite::setPose(Position position)
{
    hitbox.pose = position;
}

/**
 * @brief Sets the position of the sprite
 * @param x The new x position of the sprite
 * @param y The new y position of the sprite
 * @author Isaac Hershhorn
 * Written to allow the position of a sprite to be easily set
 */
void Sprite::setPose(int x, int y)
{
    hitbox.pose.x = x;
    hitbox.pose.y = y;
}

/**
 * @brief Shifts the sprites position
 * @param x The amount of grid spaces to shift the sprite in the x direction
 * @param y The amount of grid spaces to shift the sprite in the y direction
 * @author Isaac Hershhorn
 * Written to allow sprites to be easily shifted around
 */
void Sprite::move(int x, int y)
{
    hitbox.pose.x += x;
    hitbox.pose.y += y;
}

/**
 * @brief Adds the sprite's current image at the sprite's current location to the frame buffer
 * @param x The grid x position of the upper left of the screen
 * @param y The grid y position of the upper right of the screen
 * @param xPix The x position of the upper left of the screen within the grid space
 * @param yPix The y position of the upper left of the screen within the grid space
 * @author Isaac Hershhorn
 * Written to allow all objects extending sprite to be rendered by just calling object.render(...)
 */
void Sprite::render(int x, int y, int xPix, int yPix)
{
    /* Convert grid coordinates to pixel coordinates */
    int renderx = (hitbox.pose.x - x) * GRID_SIZE - xPix;
    int rendery = (hitbox.pose.y - y) * GRID_SIZE - yPix;
    int w = hitbox.width * GRID_SIZE;
    int h = hitbox.height * GRID_SIZE;
    /* Don't render if fully off screen */
    if (renderx + w > 0 && renderx < LCD_WIDTH && rendery + h > 0 && rendery < LCD_HEIGHT)
    {
        /* Push the current image to the frame buffer */
        (*images[imageIndex]).Draw(renderx, rendery);
        extraRender(x, y, xPix, yPix);
    }
}
