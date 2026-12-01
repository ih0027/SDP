#include "FEHLCD.h"
#include "FEHImages.h"
#include "FEHUtility.h"
#include "FEHKeyboard.h"
#include <unordered_map>
#include <string>
#include <vector>
#include <time.h>

/* Define constants */
/** @brief The maximum number of images that a sprite can store */
#define SPRITE_MAX_IMAGES 10
#define GRID_X 100 // TODO find real values
#define GRID_Y 100 // TODO find real values
/** The number of frames per second the game runs at  */
#define FPS 60.0

/* Define global variables (https://www.geeksforgeeks.org/cpp/cpp-global-variables/) */

/** @brief Time used for tracking fps  */
float time;

using namespace std;

/* Define structs used in the code*/
/**
 * @brief A struct to store a position. x and y represent the grid coordinate of the position. (0,0) is the upper right of the grid.
 */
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

/* Define abstract classes used in the code */
/**
 * @brief An abstract class to manage all sprites that will be displayed to the screen. Will be inherited by all objects that will need to be rendered.
 * @author Isaac Hershhorn
 * Written to provide a base class for all things that will be displayed to the screen
 * Written referencing https://www.w3schools.com/cpp/cpp_inheritance.asp and other pages in the section for information on inheritance and protected
 * Also referenced https://www.w3schools.com/cpp/cpp_polymorphism.asp and other pages in the section for information on virtual functions and abstract classes
 */
class Sprite
{
    /* Values that should be accessed by classes inheriting this class */
protected:
    /* An array of all possible images for the sprite to display */
    FEHImage *images[SPRITE_MAX_IMAGES];
    /* The array of the current image being displayed */
    int imageIndex;
    void addImages(FEHImage *images[], int imageCount);

public:
    /* A box representing the position and size of the sprite */
    Box hitbox;

    void setPose(Position position);
    void setPose(int x, int y);

    void move(int x, int y);

    void render(int x, int y, int xPix, int yPix);

    /**
     * @brief A base template to allow all sprite based objects to have an update method
     * @author Isaac Hershhorn
     * Written referencing www.w3schools.com/cpp/cpp_abstract_classes.asp
     * TODO figure out parameters
     */
    virtual void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) = 0;

    /**
     * @brief A base template to allow sprites to check if other sprites are avaiable to recieve an item
     * @param direction The direction that the item is being passed in from. 0 is right, 1 is above, 2 is left, and 3 is right.
     * @param item The id of the item being passed in
     * @returns A boolean value representing whether the item can be passed to this sprite
     * @author Isaac Hershhorn
     * Returns false by default so that sprites that can never accept items don't have to implement this method.
     */
    virtual bool canRecieve(int direction, int item)
    {
        return false;
    };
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
    FEHImage *get(string image);
    FEHImage **gets(vector<string> images);
    void load(FEHImage *array[SPRITE_MAX_IMAGES], vector<string> images);
};

/* Define a static image manager to be used for all image management */
static ImageManager im;

/* Define classes to represent different buildings in the game. These classes all extend Sprite */
/**
 * @brief A class to represent an empty point on the world array
 * @author Isaac Hershhorn
 * Written to allow empty spaces to exist on the world array without special handling
 */
class EmptySprite : public Sprite
{
public:
    EmptySprite(int x, int y, Sprite *array[GRID_Y][GRID_X]);

    /**
     * @brief Updates the empty sprite by doing nothing
     * @param above The pointer to the sprite above this sprite
     * @param below The pointer to the sprite below this sprite
     * @param left The pointer to the sprite to the left of this sprite
     * @param right The pointer to the sprite to the right of this sprite
     * @author Isaac Hershhorn
     * Written to allow empty sprites to have their .update() function called without extra processing
     */
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}
};

/**
 * @brief Stuff
 */
class ConveyorBelt : public Sprite
{
private:
    int heldItem = 0;

public:
    ConveyorBelt()
    {
        im.load(images, {""});
    }
};

class Camera
{

public:
    /*Variables for moving the camera*/
    int PanX = 0;
    int PanY = 0;
    int CamMovement = 10;
    int xPix = 0;
    int yPix = 0;

    /*Function that takes the variables and moves the camera */
    void CameraPan();
};

/* Declare functions used in the code */
void startFrame();
void endFrame();

/* Main program */
int main()
{
    /* Initialize Global Variables */
    int clickx, clicky;
    bool isClicking;
    int playerx, playery;
    Camera cam;

    FEHImage *l[SPRITE_MAX_IMAGES] = {im.get("dog.png")};
    /* Main Game Loop */
    LCD.Write("Touch the screen");
    while (true)
    {
        /* Render World */
        if (LCD.Touch(&clickx, &clicky))
        {
            LCD.Write("Screen touched");
            Sleep(150);
        }

        /*Camerapan if player pressed wasd or arrowkeys
        Use cam.xPix or cam.yPix for the sprites*/
        cam.CameraPan();

        LCD.Update();
        /* Process player movement */
    }
}

/* Function definitions */

/* Camera movement function definitions */
void Camera::CameraPan()
{

    /*Takes the key input of a capital of lower case and moves the screen that way*/
    if (Keyboard.areAnyPressed({KEY_W, KEY_UP}))
    {
        PanY = PanY - CamMovement;
        yPix = PanY;
    }
    else if (Keyboard.areAnyPressed({KEY_S, KEY_DOWN}))
    {
        PanY = PanY + CamMovement;
        yPix = PanY;
    }
    else if (Keyboard.areAnyPressed({KEY_A, KEY_LEFT}))
    {
        PanX = PanX - CamMovement;
        xPix = PanX;
    }
    else if (Keyboard.areAnyPressed({KEY_D, KEY_RIGHT}))
    {
        PanX = PanX + CamMovement;
        xPix = PanX;
    }
}

/* Sprite function definitions */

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
    int renderx = (hitbox.pose.x - x) * 10 - xPix;
    int rendery = (hitbox.pose.y - y) * 10 - yPix;
    int w = hitbox.width * 10;
    int h = hitbox.height * 10;
    /* Don't render if fully off screen */
    if (renderx + w > 0 && renderx < LCD_WIDTH && rendery + h > 0 && rendery < LCD_HEIGHT)
    {
        /* Push the current image to the frame buffer */
        (*images[imageIndex]).Draw(renderx, rendery);
    }
}

/* FEH Image Manager Function Definitions */
/**
 * @brief Returns the pointer to a loaded image or loads the image if it isn't already loaded
 * @param image The filename of the image to be loaded; should include .png
 * @returns A pointer to the requested image
 * @author Isaac Hershhorn
 * Written to allow the image manager to load images and return the pointer to them.
 */
FEHImage *ImageManager::get(string image)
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

/**
 * @brief Gets a set of images
 * @param images The images to be loaded; Intended to be used in the *.gets({"name1", "name2"}); syntax.
 * @returns A pointer to an array containing pointers to the requested images
 * @note The returned array will cease to function when gets() is called again
 * @author Isaac Hershhorn
 * Written to allow arrays of images to be more easily obtained and to allow them to be got in a single line as part of a Sprite based class's definition
 * Referenced https://www.w3schools.com/cpp/cpp_vectors.asp for information on using vectors
 * Referenced https://www.geeksforgeeks.org/cpp/how-to-return-a-local-array-from-a-cpp-function/ for how to return an array
 */
FEHImage **ImageManager::gets(vector<string> images)
{
    /*
    Defines an output array
    The array is static so that the values that are written to it are not lost when the function ends
    */
    static FEHImage *out[SPRITE_MAX_IMAGES];

    /* Clear the static output array */
    for (int i = 0; i < SPRITE_MAX_IMAGES; i++)
    {
        out[i] = NULL;
    }

    /* Loop through all passed in image names or until the output array is full */
    for (int i = 0; i < min(int(images.size()), SPRITE_MAX_IMAGES); i++)
    {
        /* For each add the image of that name to the output array */
        out[i] = get(images[i]);
    }
    /* Return a pointer to the output array */
    return out;
}

/**
 * @brief Loads a set of images into a provided array
 * @param images The images to be loaded; Intended to be used in the *.gets({"name1", "name2"}); syntax.
 * @param array The array to put the images into
 * @author Isaac Hershhorn
 * Written to allow arrays of images to be easily loaded into an existing array
 */
void ImageManager::load(FEHImage *array[SPRITE_MAX_IMAGES], vector<string> images)
{
    /* Load the images */
    FEHImage **q = gets(images);

    /* Copy the images into the provided array */
    for (int i = 0; i < SPRITE_MAX_IMAGES; i++)
    {
        array[i] = q[i];
    }
}

/* Empty sprite function definitions */
/**
 * @brief Creates an empty sprite instance and adds it to the world array
 * @param x The grid x position of the empty sprite
 * @param y The grid y position of the empty sprite
 * @param array The world array
 * @returns The empty sprite created
 * @author Isaac Hershhorn
 * Written to allow empty sprites to be easily created and added to world array
 * Written referencing https://www.geeksforgeeks.org/cpp/this-pointer-in-c/
 */
EmptySprite::EmptySprite(int x, int y, Sprite *array[GRID_Y][GRID_X])
{
    im.load(images, {""}); // TODO add empty image sprite
    imageIndex = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    setPose(x, y);
    array[x][y] = this;
}

/* Other function definitions */
/**
 * @brief Starts a frame. Should always be run at the beginning of a frame before any processing. 
 * @author Isaac Hershhorn
 * Written to allow a frame to be easily and consistently started.
 */
void startFrame()
{
    time = TimeNow();
}

/** 
 * @brief Sleeps for a certain amount of time to allow a consistent fps to be mantained. Should be run after all processing for a frame is done. 
 * @author Isaac Hershhorn
 * Written to allow frames to be easily and consistently ended while mantaining a constant fps 
 */
void endFrame()
{
    Sleep((1 / FPS) - (time - TimeNow()));
}