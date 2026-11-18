#include "FEHLCD.h"
#include "FEHImages.h"
#include <unordered_map>
#include <string>

/* Define constants */

/** The maximum number of images that a sprite can store */
#define SPRITE_MAX_IMAGES 10

using namespace std;

struct
{
    int x;
    int y;
} typedef Position;

/* Defines a box. Pose is the position of the upper left of the box*/
struct
{
    Position pose;
    int height, width;
} typedef Box;

/**
 * @brief A class to manage all sprites that will be displayed to the screen. 
 * @author ****
 * Written to provide a base class for all things that will be displayed to the screen
 */
class Sprite
{
private:
    FEHImage *images[SPRITE_MAX_IMAGES];
    int imageIndex;

public:
    /* A hitbox representing the position and size of the sprite */
    Box hitbox;

    /**
     * @brief Sets the position of the sprite
     * @param position The new position of the sprite
     * @author ****
     * Written to allow the position of a sprite to be easily set
     */
    void setPose(Position position)
    {
        hitbox.pose = position;
    }

    /**
     * @brief Sets the position of the sprite
     * @param x The new x position of the sprite
     * @param y The new y position of the sprite
     * @author ****
     * Written to allow the position of a sprite to be easily set
     */
    void setPose(int x, int y)
    {
        hitbox.pose.x = x;
        hitbox.pose.y = y;
    }

    /**
     * @brief Shifts the sprites position
     * @param x The amount of pixels to shift the sprite in the x direction
     * @param y The amount of pixels to shift the sprite in the y direction
     * @author ****
     * Written to allow sprites to be easily shifted around 
     */
    void move(int x, int y)
    {
        hitbox.pose.x += x;
        hitbox.pose.y += y;
    }

    /** 
     * @brief Adds the sprite's current image and the sprite's current location to the frame buffer
     * @author ****
     * Written to allow sprites to be rendered by just calling sprite.render()
     */
    void render()
    {
        /* Don't render if fully off screen */
        if (hitbox.pose.x + hitbox.width > 0 && hitbox.pose.x < LCD_WIDTH && hitbox.pose.y + hitbox.height > 0 && hitbox.pose.y < LCD_HEIGHT)
        {
            /* Push the current image to the frame buffer */
            (*images[imageIndex]).Draw(hitbox.pose.x, hitbox.pose.y);
        }
    }

    /**
     * @brief Sets the image of the sprite
     * @param image The index of the new image
     * @author ****
     * Written to allow the image of a sprite to be changed
     */
    void setImage(int image)
    {
        this->imageIndex = image;
    }

    /**
     * @brief A class to manage all sprites that will be displayed to the screen
     * @param x The x position of the sprite
     * @param y The y position of the sprite
     * @param width The width of the sprite
     * @param height The height of the sprite
     * @param images An array of pointers to each potential image the sprite can display
     * @param image The index of the sprite's initial image
     * @author ****
     * Written to allow sprites to be easily assembled
     */
    Sprite(int x, int y, int width, int height, FEHImage *images[], int imageCount, int image)
    {
        hitbox.pose.x = x;
        hitbox.pose.y = y;
        hitbox.width = width;
        hitbox.height = height;
        imageIndex = image;
        /* Add passed in images to the sprite's image array up to the max number of stored images */
        for(int i = 0; i < min(SPRITE_MAX_IMAGES, imageCount); i++){
            this->images[i] = images[i];
        }
    }
};


/**
 * @brief A class to manage loading and using images
 * @author ****
 * Written to prevent loading the same image multiple times, reducing performance requirements
 * Written referencing https://www.geeksforgeeks.org/cpp/how-to-use-hashmap-in-cpp/
 */
class ImageManager
{
private:
    /* A map to store loaded images */
    unordered_map<string, FEHImage> images;

public:
    /**
     * @brief Returns the pointer to a loaded image or loads the image if it isn't already loaded
     * @param image The filename of the image to be loaded; should include .png
     * @returns A pointer to the requested image
     * @author ****
     * Written to allow the image manager to load images and return the pointer to them.
     *
     */
    FEHImage *get(std::string image)
    {
        /* If the image isn't already loaded, load it and add it to the images map */
        if (images.find(image) == images.end())
        {
            images[image] = FEHImage();
            images[image].Open(image.c_str());
        }

        /* Return the pointer to the requested image */
        return &images[image];
    }
};

int main()
{
    /* Initialize Global Variables */
    int clickx, clicky;
    bool isClicking;
    int playerx, playery;
    ImageManager im = ImageManager();

    FEHImage *l[SPRITE_MAX_IMAGES] = {im.get("dog.png")};
    Sprite a = Sprite(1,1,1,1,l,1,0);
    /* Main Game Loop */
    while (true)
    {
        /* Render World */
        
        a.render();
        LCD.Update();
        /* Process player movement */
    }
}