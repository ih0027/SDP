#include "Sources.h"

using namespace std; 

/**
 * @brief Initializes a garbage object
 * @param hasImage Whether the garbage object should display an image
 */
Garbage::Garbage(bool hasImage){
    imageIndex = 0;
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 2;
    hitbox.height = 2;
    this->hasImage = hasImage;
    if(hasImage){
        images[0] = im.get("landfill.png");
    } else {
        images[0] = im.get("empty.png");
    }
    
}

/**
 * @brief Updates a garbage object by sending a production signal to all adjacent sprites
 * @param all The pointers to adjacent sprites 
 */
void Garbage::update(Sprite *above, Sprite *below, Sprite *left, Sprite *right){
    /* Send a source signal to all adjacent sprites */
    above->recieve(-1);
    below->recieve(-1);
    left->recieve(-1);
    right->recieve(-1);
}

/**
 * @brief Updates a source object
 * @param all The pointers to adjacent sprites
 * @author Isaac Hershhorn
 * Written to allow all source objects to be updated with a common method 
 */
void Source::update(Sprite *above, Sprite *below, Sprite *left, Sprite *right)
{
    /* Check if the source is next to a garbage dump */
    if (hasSource)
    {
        /* Check if it is time for a new item to be produced */
        cycles++;
        if (cycles > requiredCycles)
        {
            /* Find the sprite to be passed to and check if it can be passed, if so pass */
            Sprite *active;
            int d;
            switch (imageIndex)
            {
            case 0:
                active = above;
                d=3;
                break;
            case 2:
                active = left;
                d=0;
                break;
            case 4:
                active = below;
                d=1;
                break;
            case 6:
                active = right;
                d=2;
            }
            if (active->canRecieve(d, id_)){
                active->recieve(id_);
                cycles=0;
                /* Require a new production signal for next produce */
                hasSource = false;
            }
        }
    }
}

/**
 * @brief Recieves a production signal and rejects all other items 
 * @param id The id of the item to be recieved 
 */
void Source::recieve(int id){
    /* Only accept production signals */
    if(id < 0){
        hasSource = true;
    }
}

/**
 * @brief A base init function to be used in future sources 
 * @param id The id of the item being produced
 * @param requiredCycles The cycles required for an item to be produced
 * @param name The name of the source's base image
 */
void Source::init(int id, int requiredCycles, std::string name){
    im.fullLoad(images, name);
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    imageIndex = 0;
    this->id_ = id;
    this->requiredCycles = requiredCycles;
}

/**
 * @brief Creates a new plastic source
 */
PlasticSource::PlasticSource(){
    init(1, 10, "PlasticSource");
}

/**
 * @brief Creates a new glass source
 */
GlassSource::GlassSource(){
    init(5, 10, "GlassSource");
}

/**
 * @brief Creates a new glass source
 */
MetalSource::MetalSource(){
    init(3, 10, "MetalSource");
}

/**
 * @brief Saves a source to a file
 * @param file The file to save to 
 */
void Source::toFile(FILE* file){
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
    fwrite(&imageIndex, sizeof(int), 1, file);
    fwrite(&cycles, sizeof(int), 1, file);
    fwrite(&requiredCycles, sizeof(int), 1, file);
    fwrite(&hasSource, sizeof(bool), 1, file);
}

/**
 * @brief Loads a source from a file
 * @param file The file to load from 
 */
void Source::fromFile(FILE* file){
    fread(&imageIndex, sizeof(int), 1, file);
    fread(&cycles, sizeof(int), 1, file);
    fread(&requiredCycles, sizeof(int), 1, file);
    fread(&hasSource, sizeof(bool), 1, file);
}

/**
 * @brief Saves a garbage object to a file
 * @param file The file to save to 
 */
void Garbage::toFile(FILE* file){
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
    fwrite(&hasImage, sizeof(bool), 1, file);
}