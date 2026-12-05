#pragma once

#include <Sprite.h>

/**
 * @brief Stuff
 */
class ConveyorBelt : public Sprite
{
private:
    int heldItem = 0;

public:
    ConveyorBelt();

    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}

    int id(){
        return 1;
    }
};