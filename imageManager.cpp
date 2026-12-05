#include <FEHImages.h>
#include <unordered_map>
#include <string>

#define SPRITE_MAX_IMAGES 10

using namespace std;

/**
 * @brief A class to manage loading and using images
 * @author Isaac Hershhorn
 * Written to prevent loading the same image multiple times, reducing performance requirements
 * Written referencing https://www.geeksforgeeks.org/cpp/how-to-use-hashmap-in-cpp/
 */
class ImageManager
{
private:
    /* A map to store loaded images */
    unordered_map<string, FEHImage> images;

public:
    /* FEH Image Manager Function Definitions */
    /**
     * @brief Returns the pointer to a loaded image or loads the image if it isn't already loaded
     * @param image The filename of the image to be loaded; should include .png
     * @returns A pointer to the requested image
     * @author Isaac Hershhorn
     * Written to allow the image manager to load images and return the pointer to them.
     */
    FEHImage *get(string image)
    {
        /* If the image isn't already loaded, load it and add it to the images map */
        if (images.find(image) == images.end())
        {
            images[image] = FEHImage();
            images[image].Open(("assets/"+image).c_str());
        }

        /* Return the pointer to the requested image */
        return &images[image];
    }

    /**
     * @brief Gets a set of images
     * @param images The images to be loaded; Intended to be used in the *.gets({"name1", "name2"}); syntax.
     * @returns A pointer to an array containing pointers to the requested images
     * @note The returned array will cease to function when gets() is called again
     * @author Isaac Hershhorn
     * Written to allow arrays of images to be more easily obtained and to allow them to be got in a single line as part of a Sprite based class's definition
     * Referenced https://www.w3schools.com/cpp/cpp_vectors.asp for information on using vectors
     * Referenced https://www.geeksforgeeks.org/cpp/how-to-return-a-local-array-from-a-cpp-function/ for how to return an array
     */
    FEHImage **gets(vector<string> images)
    {
        /*
        Defines an output array
        The array is static so that the values that are written to it are not lost when the function ends
        */
        static FEHImage *out[SPRITE_MAX_IMAGES];

        /* Clear the static output array */
        for (int i = 0; i < SPRITE_MAX_IMAGES; i++)
        {
            out[i] = NULL;
        }

        /* Loop through all passed in image names or until the output array is full */
        for (int i = 0; i < min(int(images.size()), SPRITE_MAX_IMAGES); i++)
        {
            /* For each add the image of that name to the output array */
            out[i] = get(images[i]);
        }
        /* Return a pointer to the output array */
        return out;
    }

    /**
     * @brief Loads a set of images into a provided array
     * @param images The images to be loaded; Intended to be used in the *.gets({"name1", "name2"}); syntax.
     * @param array The array to put the images into
     * @author Isaac Hershhorn
     * Written to allow arrays of images to be easily loaded into an existing array
     */
    void load(FEHImage *array[SPRITE_MAX_IMAGES], vector<string> images)
    {
        /* Load the images */
        FEHImage **q = gets(images);

        /* Copy the images into the provided array */
        for (int i = 0; i < SPRITE_MAX_IMAGES; i++)
        {
            array[i] = q[i];
        }
    }

    /**
     * @brief Fully loads a sprite array using the standard order of [up, tup, left, tleft, down, tdown, right, tright]
     * @param array The array to load into
     * @param base The string representing the name of the image to be loaded without the file extension or direction
     * @author Isaac Hershhorn
     * Written to allow standard order sprite arrays to be easily loaded
     */
    void fullLoad(FEHImage *array[SPRITE_MAX_IMAGES], string base)
    {
        load(array, {base + "Up.png", base + "TransUp.png", base + "Left.png", base + "TransLeft.png", base + "Down.png", base + "TransDown.png", base + "Right.png", base + "TransRight.png"});
    }
};

/* Define a static image manager to be used for all image management */
static ImageManager im;
