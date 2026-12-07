#include <Background.h>

/**
 * @brief Creates a new background object
 * @param imageName The name of the background image
 * @author Isaac Hershhorn
 * Written to allow backgrounds to be easily created
 */
Background::Background(std::string imageName)
    {
        hitbox.pose.x = 0;
        hitbox.pose.y = 0;
        hitbox.width = 100;
        hitbox.height = 100;
        images[0] = im.get(imageName);
        imageIndex = 0;
    }