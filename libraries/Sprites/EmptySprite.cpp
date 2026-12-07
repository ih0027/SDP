#include <EmptySprite.h>

/**
 * @brief Creates an empty sprite instance and adds it to the world array
 * @param x The grid x position of the empty sprite
 * @param y The grid y position of the empty sprite
 * @param array The world array
 * @returns The empty sprite created
 * @author Isaac Hershhorn
 * Written to allow empty sprites to be easily created and added to world array
 * Written referencing https://www.geeksforgeeks.org/cpp/this-pointer-in-c/
 */
EmptySprite::EmptySprite(int x, int y, Sprite *array[GRID_X][GRID_Y])
{
    imageIndex = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    setPose(x, y);
    array[x][y] = this;
}

/**
 * @brief Initializes an empty sprite
 * @author Isaac Hershhorn
 * Written to allow empty sprites to be easily initialized without data 
 */
EmptySprite::EmptySprite()
{
    hitbox.height = 1;
    hitbox.width = 1;
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    imageIndex = 0;
}

/**
 * @brief Saves an empty sprite to a file
 * @param file The file to save the sprite to
 * @author Isaac Hershhorn
 * Written to allow empty sprites to be saved as a sprite
 */
void EmptySprite::toFile(FILE *file)
{
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
}