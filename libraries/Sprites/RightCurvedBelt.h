#pragma once

#include <Sprite.h>
#include <Camera.h>

/**
 * @brief A class to represent a belt that curves to the right
 * @author Isaac Hershhorn
 * Written to allow belts to curve
 */
class RightCurvedBelt : public Sprite
{
private:
    // The id of the currently held items
    int heldItem = 0;
    // The position of the held item and when it should move again 
    int itemPosition = -1, moveCycles=0;

public:
    RightCurvedBelt();

    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);

    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id(){
        return 3;
    }

    void recieve(int id);

    bool canRecieve(int direction, int item);
    void extraRender(int camX, int camY, int camXPix, int camYPix);

    void toFile(FILE* file);
    void fromFile(FILE* file);
};