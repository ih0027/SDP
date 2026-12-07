#pragma once

#include <Sprite.h>
#include <Camera.h>

/**
 * @brief Stuff
 */
class RightCurvedBelt : public Sprite
{
private:
    int heldItem = 0;
    int itemPosition = -1, moveCycles=0;

public:
    RightCurvedBelt();

    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);

    int id(){
        return 3;
    }

    void recieve(int id);

    bool canRecieve(int direction, int item);
    void extraRender(int camX, int camY, int camXPix, int camYPix);

    void toFile(FILE* file);
    void fromFile(FILE* file);
};