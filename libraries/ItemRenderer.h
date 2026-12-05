#pragma once

#include <FEHImages.h>
#include <ImageManager.h>

/**
 * @brief A class to be used for rendering items
 * @author Isaac Hershhorn
 * Written to allow items to be easily and consistently rendered
 */
class ItemRenderer
{
private:
    // The number of item types that exist
    static const int numItems = 0;
    // An array of images that contains the image for each item
    FEHImage *images[numItems]; // TODO update based on final number of items
    // A string that has the name of each item
    std::string items[numItems] = {};
    // The dimensions of an item
    int width = 10, height = 10;

public:
    /** TODO add comment */
    ItemRenderer();

    /** Add comment */
    void render(int id, int gridx, int gridy, int subgridx, int subgridy, int camGridx, int camGridy, int camPixelx, int camPixely);
};

/* An item rendered to be used for all item rendering */
inline ItemRenderer itemRenderer;