#pragma once

#include <Sprite.h>
#include <constants.h>

/* Define classes to represent different buildings in the game. These classes all extend Sprite */
/**
 * @brief A class to represent an empty point on the world array
 * @author Isaac Hershhorn
 * Written to allow empty spaces to exist on the world array without special handling
 */
class EmptySprite : public Sprite
{
public:
    EmptySprite(int x, int y, Sprite *array[GRID_X][GRID_Y]);

    /**
     * @brief Default constructor for offmap sprites
     * @author Isaac Hershhorn
     * Written to allow empty sprites to be created to rempresent offmap locations
     */
    EmptySprite();

    /**
     * @brief Updates the empty sprite by doing nothing
     * @param above The pointer to the sprite above this sprite
     * @param below The pointer to the sprite below this sprite
     * @param left The pointer to the sprite to the left of this sprite
     * @param right The pointer to the sprite to the right of this sprite
     * @author Isaac Hershhorn
     * Written to allow empty sprites to have their .update() function called without extra processing
     */
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}

    /**
     * @brief Renders the empty sprite by doing nothing
     * @param all Parameters for compatibility with base method
     * @author Isaac Hershhorn
     * Written to allow empty sprites to not render, improving performace
     */
    void render(int x, int y, int xPix, int yPix) {}

    void preview(Camera cam) {}

    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id(){
        return 0;
    }

    void toFile(FILE* file);
    void fromFile(FILE* file) {};
};
