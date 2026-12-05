#pragma once

#include <unordered_map>
#include <FEHImages.h>
#include <string>
#include <vector>
#include <constants.h>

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
    std::unordered_map<std::string, FEHImage> images;

public:
    FEHImage *get(std::string image);
    FEHImage **gets(std::vector<std::string> images);
    void load(FEHImage *array[SPRITE_MAX_IMAGES], std::vector<std::string> images);
    void fullLoad(FEHImage *array[SPRITE_MAX_IMAGES], std::string base);
};

/* Define an image manager to be used for all image management */
inline ImageManager im;