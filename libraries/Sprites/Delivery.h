#pragma once

#include "Sprite.h"
#define MIN_ENTRIES 10

class Delivery : public Sprite
{
private:
    int score;
    bool isCore, hasImage;
    /* Variables for calulating score per minute */
    int frames = 0, seconds = 0, frameData[60], minData[MIN_ENTRIES];

public:
    Delivery(bool hasImage, bool isCore);

    bool canRecieve(int direction, int item)
    {
        return true;
    };

    bool overridable()
    {
        return false;
    }

    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return -2;
    }
    void recieve(int id);
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);

    void toFile(FILE *file);
    void fromFile(FILE *file);
};