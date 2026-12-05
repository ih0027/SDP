#pragma once 

/**
 * @brief class that represents the camera movement
 * @author Brady Parker
 */
class Camera
{
public:
    /*Variables for moving the camera*/
    int PanX = 0;
    int PanY = 0;
    int CamMovement = 10;
    int xPix = 0;
    int yPix = 0;

    /*Function that takes the variables and moves the camera */
    void CameraPan();
};

