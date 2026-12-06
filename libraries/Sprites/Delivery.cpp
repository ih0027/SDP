#include "Delivery.h"
#include "constants.h"

/**
 * @brief Recieve an item and increment score based on its value
 */
void Delivery::recieve(int id)
{
    score += id; // TODO flesh out scoring system
}

Delivery::Delivery(bool hasImage, bool isCore)
{
    imageIndex = 0;
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 2;
    hitbox.height = 2;
    this->isCore = isCore;
    if (hasImage)
    {
        images[0] = im.get("Delivery.png");
    }
    else
    {
        images[0] = im.get("empty.png");
    }
    if (isCore)
    {
        /* Initialize core tracking variables */
        for (int i = 0; i < 60; i++)
        {
            frameData[i] = 0;
        }
        for (int i = 0; i < MIN_ENTRIES ; i++)
        {
            minData[i] = 0;
        }
    }
}

void Delivery::update(Sprite *above, Sprite *below, Sprite *left, Sprite *right)
{
    if (!isCore)
    {
        if (right->id() == -2)
        {
            right->recieve(score);
        }
        else
        {
            below->recieve(score);
        }
        score = 0;
    }
    else
    {
        /* Calculate and display score per minute */
        frameData[frames] = score;
        score=0;
        frames++;
        if(frames>=60){
            int s=0;
            frames=0;
            /* Find the score that second and add that to minData */
            for(int i = 0; i<60;i++){
                s+=frameData[i];
            }
            minData[seconds] = s;
            seconds++;
            /* Update score per min */
            s=0;
            for(int i = 0; i<MIN_ENTRIES;i++){
                s+=minData[i];
            }
            scorePerMin = s / ((float)(MIN_ENTRIES)) * 60.0;
            if(scorePerMin < 0.01){
                scorePerMin = 0;
            }
            std::cout << scorePerMin << std::endl;
            if(seconds>MIN_ENTRIES){
                seconds = 0;
            }
        }
    }
}