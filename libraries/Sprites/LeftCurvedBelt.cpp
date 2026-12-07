#include <LeftCurvedBelt.h>
#include <FEHUtility.h>

/**
 * @brief Initializes a new leftcurvedbelt
 * @author Isaac Hershhorn
 * Written to allow left curved belts to be easily created 
 */
LeftCurvedBelt::LeftCurvedBelt()
{
    im.fullLoad(images, "RightCurveBelt"); // Which belt direction was which changed mid development but asset names haven't been updated 
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    imageIndex = 0;
}

/**
 * @brief Updates the belt and moves items on it
 * @param all Pointers to adjacent sprites
 * @author Isaac Hershhorn
 * Written to allow left curved belts to be updated as a sprite 
 */
void LeftCurvedBelt::update(Sprite *above, Sprite *below, Sprite *left, Sprite *right)
{
    /* If an item is held try to move it */
    if (heldItem)
    {
        moveCycles++;
        /* Check if the item should be moved */
        if (moveCycles > 2)
        {
            itemPosition++;
            /* If the item would move on try to move it */
            if (itemPosition > 19)
            {
                switch (imageIndex)
                {
                case 0:
                    /* Check if the item can be recieved */
                    if (above->canRecieve(3, heldItem))
                    {
                        /* If so pass it on */
                        above->recieve(heldItem);
                        heldItem = 0;
                    }
                    else
                    {
                        /* Else push it back to the end of the belt*/
                        itemPosition = 19;
                    }
                    break;
                case 2:
                    /* Check if the item can be recieved */
                    if (left->canRecieve(0, heldItem))
                    {
                        left->recieve(heldItem);
                        heldItem = 0;
                    }
                    else
                    {
                        itemPosition = 19;
                    }
                    break;
                case 4:
                    /* Check if the item can be recieved */
                    if (below->canRecieve(1, heldItem))
                    {
                        below->recieve(heldItem);
                        heldItem = 0;
                    }
                    else
                    {
                        itemPosition = 19;
                    }
                    break;
                case 6:
                    /* Check if the item can be recieved */
                    if (right->canRecieve(2, heldItem))
                    {
                        right->recieve(heldItem);
                        heldItem = 0;
                    }
                    else
                    {
                        itemPosition = 19;
                    }
                    break;
                }
            }
            moveCycles = 0;
        }
    }
}

/**
 * @brief Recieves an item onto a left curved belt
 * @param id The id of the item to recieve
 * @author Isaac Hershhorn
 * Written to allow left curved belts to recieve as a sprite 
 */
void LeftCurvedBelt::recieve(int id)
{
    /* If recieving a production signal reject it */
    if(id<0){
        return;
    }
    heldItem = id;
    itemPosition = 0;
}

/**
 * @brief Returns if an item can be recieved
 * @param direction The direction the item is being passed from
 * @param item The id of the item being passed
 * @returns Whether the item can be accepted
 * @author Isaac Hershhorn
 * Written to allow sprites to check if adjacent belts can recieve 
 */
bool LeftCurvedBelt::canRecieve(int direction, int item)
{
    /* If an item is already held, another can't be accepted */
    if (heldItem)
    {
        return false;
    }
    /* If the item is being passed to the back of the belt it can be accepted */
    if ((direction == 0 && imageIndex == 4) || (direction == 1 && imageIndex == 6) || (direction == 2 && imageIndex == 0) || (direction == 3 && imageIndex == 2))
    {
        return true;
    }
    return false;
}

/**
 * @brief Renders the currently held item on the belt
 * @author Isaac Hershhorn
 * Written to allow belts to show items on them
 */
void LeftCurvedBelt::extraRender(int camX, int camY, int camXPix, int camYPix)
{
    if (heldItem)
    {
        switch (imageIndex)
        {
        case 0:
            if (itemPosition < 10)
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, itemPosition-5, 5, camX, camY, camXPix, camYPix);
            }
            else
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 5, 15 - itemPosition, camX, camY, camXPix, camYPix);
            }
            break;
        case 2:
            if (itemPosition < 10)
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 5, 15 - itemPosition, camX, camY, camXPix, camYPix);
            }
            else
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 15 - itemPosition, 5, camX, camY, camXPix, camYPix);
            }
            break;
        case 4:
            if (itemPosition < 10)
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 15 - itemPosition, 5, camX, camY, camXPix, camYPix);
            }
            else
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 5, itemPosition - 5, camX, camY, camXPix, camYPix);
            }
            break;
        case 6:
            if (itemPosition < 10)
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 5, itemPosition - 5, camX, camY, camXPix, camYPix);
            }
            else
            {
                itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, itemPosition - 5, 5, camX, camY, camXPix, camYPix);
            }
            break;
        }
    }
}

/**
 * @brief Saves a left belt to a file
 * @param file The file to save to
 * @author Isaac Hershhorn
 * Written to allow left belts to be saved as a sprite
 */
void LeftCurvedBelt::toFile(FILE* file){
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
    fwrite(&imageIndex, sizeof(int), 1, file);
    fwrite(&heldItem, sizeof(int), 1, file);
    fwrite(&itemPosition, sizeof(int), 1, file);
    fwrite(&moveCycles, sizeof(int), 1, file);
}

/**
 * @brief Loads a left belt from a file
 * @param file The file to load from
 * @author Isaac Hershhorn
 * Written to allow left belts to be loaded as a sprite 
 */
void LeftCurvedBelt::fromFile(FILE* file){
    fread(&imageIndex, sizeof(int), 1, file);
    fread(&heldItem, sizeof(int), 1, file);
    fread(&itemPosition, sizeof(int), 1, file);
    fread(&moveCycles, sizeof(int), 1, file);
}