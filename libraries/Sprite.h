#pragma once

#include <constants.h>
#include <FEHImages.h>
#include <structs.h>
#include <Camera.h>
#include <Shared.h>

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

    virtual void render(int x, int y, int xPix, int yPix);

    /**
     * @brief A base template to allow all sprite based objects to have an update method
     * @author Isaac Hershhorn
     * Written referencing www.w3schools.com/cpp/cpp_abstract_classes.asp
     * TODO figure out parameters
     */
    virtual void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) = 0;

    /**
     * @brief A base template to allow sprites to check if other sprites are avaiable to recieve an item
     * @param direction The direction that the item is being passed in from. 0 is right, 1 is above, 2 is left, and 3 is below.
     * @param item The id of the item being passed in
     * @returns A boolean value representing whether the item can be passed to this sprite
     * @author Isaac Hershhorn
     * Returns false by default so that sprites that can never accept items don't have to implement this method.
     */
    virtual bool canRecieve(int direction, int item)
    {
        return false;
    };

    /**
     * @brief A base template that allows the placer to check if sprites can be overridden
     * @returns Whether the sprite can be overridden
     * @author Isaac Hershhorn
     * Written to allow checking for whether a sprite can be overridden for placing
     */
    virtual bool overridable()
    {
        return true;
    }

    /**
     * @brief Rotates the sprite 90 degrees counter clockwise or sets its rotation
     * @param set The rotation to set the sprite to; 1 is up, 2 is left, 3 is down, 4 is right.
     * @author Isaac Hershhorn
     * Written to allow sprites to be easily and consistently rotated
     * @note Requires sprite images to be ordered as [up, tup, left, tleft, down, tdown, right, tright]
     */
    virtual void rotate(int set = -1);

    /**
     * @brief A void that will always run after render
     * @param camX The x position of the camera
     * @param camY The y position of the camera
     * @param camXPix The pixel x position of the camera
     * @param camYPix The pixel y position of the camera
     * @author Isaac Hershhorn
     * Written to allow code to be added to render without altering render
     */
    virtual void extraRender(int camX, int camY, int camXPix, int camYPix) {}

    /**
     * @brief Renders a preview of the sprite at the current mouse grid position
     * @param cam The camera
     * @author Isaac Hershhorn
     * Written to allow Sprites to be easily and consistently previewed
     * @note Expects sprites to be ordered as [..., current Sprite, preview of current sprite, ...]
     */
    virtual void preview(Camera cam);

    virtual void place(Camera cam, Sprite *world[GRID_X][GRID_Y]);

    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written sprites to be differentiated between 
     */
    virtual int id() = 0;

    /**
     * @brief A method for processing recieving an item
     * @param id The id of the item being passed
     * @author Isaac Hershhorn
     * Written to allow sprites to easily and consistently recieve items
     */
    virtual void recieve(int id){}

    virtual ~Sprite() = default;

    virtual void toFile(FILE* file)=0;
    virtual void fromFile(FILE* file)=0;
};