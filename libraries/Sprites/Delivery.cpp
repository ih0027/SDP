#include "Delivery.h"
#include "constants.h"

/**
 * @brief Recieve an item and increment score based on its value
 */
void Delivery::recieve(int id)
{
    /* Base items are one point */
    if(id == 1 || id == 3 || id == 5){
        score+=1;
    } else if (id==2||id==4||id==6){
        /* Processed base items are 2 points */
        score+=2;
    } else if (id==7||id==8||id==9){
        /* Level 2 items are 6 points */
        score +=6;
    } else if(id==10){
        /* Finished items are 20 points */
        score +=20;
    }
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
    this->hasImage = hasImage;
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
            /* Add to material recycled */
            MATERIALRCLD+=std::max(0,s);
            MATERIALRCLD = std::max(MATERIALRCLD, 0);
            std::cout << s << " " << MATERIALRCLD;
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

void Delivery::toFile(FILE* file){
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
    fwrite(&hasImage, sizeof(bool), 1, file);
    fwrite(&imageIndex, sizeof(int), 1, file);
    fwrite(&isCore, sizeof(bool), 1, file);
}

void Delivery::fromFile(FILE* file){
    fread(&imageIndex, sizeof(int), 1, file);
    fread(&isCore, sizeof(bool), 1, file);
}