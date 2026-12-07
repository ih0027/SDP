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

    int id()
    {
        return -2;
    }
    void recieve(int id);
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);
    
    void toFile(FILE* file);
    void fromFile(FILE* file);
};