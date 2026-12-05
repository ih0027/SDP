#include <ItemRenderer.h>
#include <Shared.h>

using namespace std;

ItemRenderer::ItemRenderer()
{
    // Loads all images into images array
    for (int i = 0; i < numItems; i++)
    {
        images[i] = im.get(items[i]);
    }
}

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

void ItemRenderer::blitz(){
    while(q.size()){
        Render i = q.front();
        images[i.id]->Draw(i.x,i.y);
        q.pop();
    }
}