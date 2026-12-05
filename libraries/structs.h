#pragma once 

/* Define structs used in the code*/

/**
 * @brief A struct to store a position. x and y represent the grid coordinate of the position. (0,0) is the upper right of the grid.
 */
struct
{
    int x;
    int y;
} typedef Position;

/* Defines a box. Pose is the position of the upper left of the box*/
struct
{
    Position pose;
    int height, width;
} typedef Box;