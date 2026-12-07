#include "Producers.h"
#include <string>

using namespace std;

/**
 * @brief Updates a producer object
 * @param all The pointers to adjacent sprites
 * @author Isaac Hershhorn
 * Written to allow producers to update as sprites 
 */
void Producer::update(Sprite *above, Sprite *below, Sprite *left, Sprite *right)
{
    Sprite *array[4] = {above, left, below, right};
    /* Check if production can occur */
    bool a = true;
    for (int i = 0; i < 4; i++)
    {
        if (sides[i].id > 0 && !sides[i].status)
        {
            a = false;
        }
    }
    if (a)
    {
        frames++;
        /* Pass out produced item */
        if (frames >= requiredFrames)
        {
            frames = 0;
            int up;
            switch (imageIndex)
            {
            case 0:
                up = 0;
                break;
            case 2:
                up = 3;
                break;
            case 4:
                up = 2;
                break;
            case 6:
                up = 1;
            }
            for (int i = 0; i < 4; i++)
            {
                int sideIndex = (up + i) % 4;
                int item = sides[sideIndex].id;

                if (item < 0)
                {
                    int direction = (i + 3) % 4;

                    if (array[i]->canRecieve(direction, -item))
                    {
                        array[i]->recieve(-item);
                    }
                }
                else if (item > 0)
                {
                    sides[sideIndex].status = false;
                }
            }
        }
    }
    else
    {
        frames = 0;
    }
}

/**
 * @brief Checks if the producer can recieve an item 
 * @param direction The direction that the item is being passed in from. 0 is right, 1 is above, 2 is left, and 3 is below.
 * @param item The id of the item being passed in
 * @returns A boolean value representing whether the item can be passed to this sprite
 * @author Isaac Hershhorn
 */
bool Producer::canRecieve(int direction, int item)
{
    /* Rotate direction to be relative to the producer */
    direction = (direction-1)%4;
    direction = (direction<0)? 3:direction;
    for(int i =0; i<imageIndex/2;i++){
        direction = (direction-1)%4;
        direction = (direction<0)? 3:direction;
    }

    /* Check if the item matches the input of that side */
    if (item == sides[direction].id)
    {
        sides[direction].status = true;
        return true;
    }
    return false;
}

/**
 * @brief A recieve function. For producers all the recieve logic runs in canRecieve
 */
void Producer::recieve(int id)
{
}

/**
 * @brief A function to init classes extending producer
 * @param sides The required item for each side. 0 is right, 1 is above, 2 is left, and 3 is below. If the side is a positive number, that is an input. If it is negative, that is an output.
 * @author Isaac Hershhorn
 * Written to allow classes extending producer to have simple constructors 
 */
void Producer::init(int sides[4], int requiredFrames, string name)
{
    im.fullLoad(images, name);
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    imageIndex = 0;
    this->sides[0] = {sides[0], (sides[0] > 0) ? false : true}; // https://www.geeksforgeeks.org/cpp/cpp-ternary-or-conditional-operator/
    this->sides[1] = {sides[1], (sides[1] > 0) ? false : true};
    this->sides[2] = {sides[2], (sides[2] > 0) ? false : true};
    this->sides[3] = {sides[3], (sides[3] > 0) ? false : true};
    this->requiredFrames = requiredFrames;
}

/**
 * @brief Constructs a plastic smelter
 * @author Isaac Hershhorn
 */
PlasticSmelter::PlasticSmelter()
{
    int sides[4] = {-2, 0, 1, 0};
    init(sides, 20, "PlasticSmelter");
}

/**
 * @brief Constructs a glass smelter
 * @author Isaac Hershhorn
 */
GlassSmelter::GlassSmelter()
{
    int sides[4] = {-6, 0, 5, 0};
    init(sides, 20, "GlassSmelter");
}

/**
 * @brief Constructs a metal smelter
 * @author Isaac Hershhorn
 */
MetalSmelter::MetalSmelter()
{
    int sides[4] = {-4, 0, 3, 0};
    init(sides, 20, "MetalSmelter");
}

/* Level 2 producers */

/**
 * @brief Constructs a metal glass producer
 * @author Isaac Hershhorn
 */
MetalGlassProducer::MetalGlassProducer()
{
    int sides[4] = {-7, 6, 4, 0};
    init(sides, 20, "MetalGlassProduce");
}

/**
 * @brief Constructs a metal plastic 
 * @author Isaac Hershhorn
 */
MetalPlasticProducer::MetalPlasticProducer()
{
    int sides[4] = {-9, 2, 4, 0};
    init(sides, 20, "MetalPlasticProducer");
}

/**
 * @brief Constructs a glass plastic producer
 * @author Isaac Hershhorn
 */
GlassPlasticProducer::GlassPlasticProducer()
{
    int sides[4] = {-8, 6, 2, 0};
    init(sides, 20, "GlassPlasticProducer");
}

/* Level 3 producers */

/**
 * @brief Constructs a final 
 * @author Isaac Hershhorn
 */
FinalProducer::FinalProducer()
{
    int sides[4] = {-10, 9, 7, 8};
    init(sides, 20, "FinalProducer");
}

/**
 * @brief Saves a producer to a file
 * @param file The file to save to 
 * @author Isaac Hershhorn
 * Written to allow all producers to be saved by a common method
 */
void Producer::toFile(FILE* file){
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
    fwrite(&imageIndex, sizeof(int), 1, file);
    fwrite(&frames, sizeof(int), 1, file);
    fwrite(&sides[0], sizeof(sideData), 1, file);
    fwrite(&sides[1], sizeof(sideData), 1, file);
    fwrite(&sides[2], sizeof(sideData), 1, file);
    fwrite(&sides[3], sizeof(sideData), 1, file);
}

/**
 * @brief Loads a producer from a file
 * @param file The file to load from 
 * @author Isaac Hershhorn
 * Written to allow all producers to be loaded by a common method
 */
void Producer::fromFile(FILE* file){
    fread(&imageIndex, sizeof(int), 1, file);
    fread(&frames, sizeof(int), 1, file);
    fread(&sides[0], sizeof(sideData), 1, file);
    fread(&sides[1], sizeof(sideData), 1, file);
    fread(&sides[2], sizeof(sideData), 1, file);
    fread(&sides[3], sizeof(sideData), 1, file);
}