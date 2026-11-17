#include "FEHLCD.h"
#include "FEHImages.h"
#include <unordered_map>
#include <string>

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

class Sprite;
class ImageManager;

int main()
{
    /* Initialize Global Variables */
    int clickx, clicky;
    bool isClicking;
    int playerx, playery;

    /* Main Game Loop */
    while (true)
    {
        /* Render World */

        /* Process player movement */
    }
}

class Sprite
{
private:
    FEHImage frames[10];
    int frame;

public:
    Box hitbox;

    void setPose(Position position)
    {
        hitbox.pose = position;
    }

    void setPose(int x, int y)
    {
        hitbox.pose.x = x;
        hitbox.pose.y = y;
    }

    void move(int x, int y)
    {
        hitbox.pose.x += x;
        hitbox.pose.y += y;
    }

    void render()
    {
        /* Don't render if fully off screen */
        if (hitbox.pose.x + hitbox.width > 0 && hitbox.pose.x < LCD_WIDTH && hitbox.pose.y + hitbox.height > 0 && hitbox.pose.y < LCD_HEIGHT)
        {
            frames[frame].Draw(hitbox.pose.x, hitbox.pose.y);
        }
    }

    void setFrame(int frame)
    {
        this->frame = frame;
    }

    Sprite(int x, int y, int width, int height, FEHImage frames[10], int frame)
    {
        hitbox.pose.x = x;
        hitbox.pose.y = y;
        hitbox.width = width;
        hitbox.height = height;
    }
};


/**
 * @brief A class to manage loading and using images
 * @author Isaac Hershhorn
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
     * @author Isaac Hershhorn
     * Written to allow the image manager to load images and return the pointer to them.
     *
     */
    FEHImage *getImage(std::string image)
    {
        /* If the image isn't already loaded, load it and add it to the images map */
        if (images.find(image) == images.end())
        {
            FEHImage loaded;
            loaded.Open(image.c_str());
            images[image] = loaded;
        }

        /* Return the pointer to the requested image */
        return &images[image];
    }
};