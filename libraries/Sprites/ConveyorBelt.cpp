#include <ConveyorBelt.h>
#include <FEHUtility.h>

/**
 * @brief Creates a new conveyor belt
 * @author Isaac Hershhorn
 * Written to allow belts to be easily created
 */
ConveyorBelt::ConveyorBelt()
{
    im.fullLoad(images, "Belt");
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    imageIndex = 0;
}

/**
 * @brief Updates the conveyor belt
 * @param all The pointers to adjacent sprites
 * @author Isaac Hershhorn
 * Written to allow belts to be updated like any other sprite 
 */
void ConveyorBelt::update(Sprite *above, Sprite *below, Sprite *left, Sprite *right)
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
 * @brief Recieves a passed in item
 * @param id The id of the passed in item
 * @author Isaac Hershhorn
 * Written to allow belts to revieve items 
 */
void ConveyorBelt::recieve(int id)
{
    /* If recieving a production signal reject it */
    if(id<0){
        return;
    }
    heldItem = id;
    itemPosition = 0;
}

/**
 * @brief Returns if a belt can recieve an item
 * @param direction The direction the item is being passed in from
 * @param item The id of the item
 * @author Isaac Hershhorn
 * Written to allow belts to return if they can recieve items 
 */
bool ConveyorBelt::canRecieve(int direction, int item)
{
    /* If an item is already held, another can't be accepted */
    if (heldItem)
    {
        return false;
    }
    /* If the item is being passed to the back of the belt it can be accepted */
    if ((direction == 0 && imageIndex == 2) || (direction == 1 && imageIndex == 4) || (direction == 2 && imageIndex == 6) || (direction == 3 && imageIndex == 0))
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
void ConveyorBelt::extraRender(int camX, int camY, int camXPix, int camYPix)
{
    if (heldItem)
    {
        switch (imageIndex)
        {
        case 0:
            itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 5, 15 - itemPosition, camX, camY, camXPix, camYPix);
            break;
        case 2:
            itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 15 - itemPosition, 5, camX, camY, camXPix, camYPix);
            break;
        case 4:
            itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, 5, itemPosition-5, camX, camY, camXPix, camYPix);
            break;
        case 6:
            itemRenderer.render(heldItem, hitbox.pose.x, hitbox.pose.y, itemPosition-5, 5, camX, camY, camXPix, camYPix);
            break;
        }
    }
}

/* Written referencing https://www.geeksforgeeks.org/c/basics-file-handling-c/ */
/**
 * @brief Saves a belt to a file
 * @param file The file to save the belt to
 * @author Isaac Hershhorn
 * Written to allow belts to be consistently saved
 */
void ConveyorBelt::toFile(FILE* file){
    int id = this->id();
    fwrite(&id, sizeof(int), 1, file);
    fwrite(&imageIndex, sizeof(int), 1, file);
    fwrite(&heldItem, sizeof(int), 1, file);
    fwrite(&itemPosition, sizeof(int), 1, file);
    fwrite(&moveCycles, sizeof(int), 1, file);
}

/**
 * @brief Loads a belt from file
 * @param file The file to loads the belt from
 * @author Isaac Hershhorn
 * Written to allow belts to be consistently loaded
 */
void ConveyorBelt::fromFile(FILE* file){
    fread(&imageIndex, sizeof(int), 1, file);
    fread(&heldItem, sizeof(int), 1, file);
    fread(&itemPosition, sizeof(int), 1, file);
    fread(&moveCycles, sizeof(int), 1, file);
}