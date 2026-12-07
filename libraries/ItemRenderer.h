#pragma once

#include <FEHImages.h>
#include <ImageManager.h>
#include <queue>

/* Stores an item to be rendered */
struct
{
    int id, x, y;
} typedef Render;

/**
 * @brief A class to be used for rendering items
 * @author Isaac Hershhorn
 * Written to allow items to be easily and consistently rendered
 */
class ItemRenderer
{
private:
    // The number of item types that exist
    static const int numItems = 10;
    // An array of images that contains the image for each item
    FEHImage *images[numItems]; // TODO update based on final number of items
    // A string that has the name of each item
    std::string items[numItems] = {"Plastic.png", "PlasticBlock.png", "MetalCan.png", "MetalBlock.png", "GlassJar.png", "GlassBlock.png", "GlassMetal.png",  "GlassPlastic.png", "MetalPlastic.png", "FinalProduct.png"};
    // The dimensions of an item
    int width = 10, height = 10;
    /* Stores the queue of items to be rendered */
    std::queue<Render> q;

public:
    /** TODO add comment */
    ItemRenderer();

    /** Add comment */
    void render(int id, int gridx, int gridy, int subgridx, int subgridy, int camGridx, int camGridy, int camPixelx, int camPixely);

    /**
     * @brief Pushes all queued renders to the screen
     */
    void blitz();
};
