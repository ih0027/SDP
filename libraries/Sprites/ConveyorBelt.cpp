#include <ConveyorBelt.h>

ConveyorBelt::ConveyorBelt()
{
    im.fullLoad(images, "Belt");
    hitbox.pose.x = 0;
    hitbox.pose.y = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    imageIndex = 0;
}