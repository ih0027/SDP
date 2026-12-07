#pragma once

#include <Sprite.h>
#include <Camera.h>

/**
 * @brief A class to represent a conveyor belt
 * @author Isaac Hershhorn
 */
class ConveyorBelt : public Sprite
{
private:
    // The belt's currently held item
    int heldItem = 0;
    // The position of the item on the belt and how long until it moves again
    int itemPosition = -1, moveCycles=0;

public:
    ConveyorBelt();

    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);

    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id(){
        return 1;
    }

    void recieve(int id);

    bool canRecieve(int direction, int item);
    void extraRender(int camX, int camY, int camXPix, int camYPix);

    void toFile(FILE* file);
    void fromFile(FILE* file);
};