#pragma once 
#include <Sprite.h>
#include <ImageManager.h>

/**
 * @brief A class to represent a background
 * @author Isaac Hershhorn
 * Written to allow backgrounds to be represented with the same sprite base class as most other displayed objects
 */
class Background : public Sprite
{
public:
    /**
     * @brief Initializes a new background
     * @param imageName The name of the image the background should display
     * @author Isaac Hershhorn
     * Written to allow backgrounds to be easily created
     */
    Background(std::string imageName);

    /**
     * @brief Updates a background by doing nothing
     * @param all Unused parameters for compatability
     * @author Isaac Hershhorn
     * Written to make backgrounds able to be handled like a normal sprite
     */
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}

    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id(){
        return -1;
    }

    void toFile(FILE* file){};
    void fromFile(FILE* file){};
};