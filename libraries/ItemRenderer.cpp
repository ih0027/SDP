#include <ItemRenderer.h>
#include <Shared.h>

using namespace std;

/**
 * @brief Creates a new item renderer object with all item images loaded
 * @author Isaac Hershhorn
 */
ItemRenderer::ItemRenderer()
{
    // Loads all images into images array
    for (int i = 0; i < numItems; i++)
    {
        images[i] = im.get(items[i]);
    }
}

/**
 * @brief Queues an item to be rendered
 * @param id The id of the item to be rendered
 * @param gridx The x grid position that the item should be rendered at 
 * @param gridy The y grid position that the item should be rendered at
 * @param subgridx The x pixel position the item should be rendered at
 * @param subgridy The y pixel posiion the item should be rendered at 
 * @param camGridx The x grid position of the camera
 * @param camGridy The y grid position of the camera
 * @param camPixelx The x pixel position of the camera
 * @param camPixely The y pixel position of the camera
 * @author Isaac Hershhorn
 * Written to allow items to be easily rendered
 */
void ItemRenderer::render(int id, int gridx, int gridy, int subgridx, int subgridy, int camGridx, int camGridy, int camPixelx, int camPixely)
{
    /* Convert grid coordinates to pixel coordinates */
    int renderx = (gridx - camGridx) * GRID_SIZE + subgridx - camPixelx;
    int rendery = (gridy - camGridy) * GRID_SIZE + subgridy - camPixely;
    int w = width * GRID_SIZE;
    int h = height * GRID_SIZE;
    /* Don't render if fully off screen */
    if (renderx + w > 0 && renderx < LCD_WIDTH && rendery + h > 0 && rendery < LCD_HEIGHT)
    {
        /* Add the current image to the render queue */
        Render r;
        r.id = id-1;
        r.x = renderx;
        r.y = rendery;
        q.emplace(r);
    }
}

/**
 * @brief Pushes all queued renders to the screen
 * @author Isaac Hershhorn
 * Written to allow items to be rendered after the world is rendered 
 */
void ItemRenderer::blitz(){
    while(q.size()){
        Render i = q.front();
        images[i.id]->Draw(i.x,i.y);
        q.pop();
    }
}