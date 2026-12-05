#include "FEHLCD.h"
#include "FEHImages.h"
#include "FEHUtility.h"
#include "FEHKeyboard.h"
#include "FEHRandom.h"
#include <unordered_map>
#include <string.h>
#include <string>
#include <vector>

// TODO Remove this
#include <utils.cpp>

/* Define constants */
/** @brief The maximum number of images that a sprite can store */
#define SPRITE_MAX_IMAGES 10
#define GRID_X 100 // TODO find real values
#define GRID_Y 100 // TODO find real values
/** The number of frames per second the game runs at  */
#define FPS 60.0
/** The number of second that must pass between simultaneous presses of a button */
#define BUTTON_DEBOUNCE 0.1
/* The number of pixels in a grid space */
#define GRID_SIZE 20

/* Define global variables (https://www.geeksforgeeks.org/cpp/cpp-global-variables/) */

/** @brief Time used for tracking fps  */
float lastTime;
/** @brief Variables for storing mouse position */
int mouseX, mouseY;
/** Stores whether the screen is currently touched */
bool screenTouched;
/** TIMEPLAYED variable for the save file */
float TIMEPLAYED;
/**Tracks the objectives completed*/
float OBJECTSCOMP = 0;
/**Track the materials recycled */
int MATERIALRCLD = 0;
/**time when started the game again */
float TIMESINCE;
float sessionStart = 0;

/* Debug variables */
FPSLog fps;

using namespace std;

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

/* Define abstract classes used in the code */
/**
 * @brief An abstract class to manage all sprites that will be displayed to the screen. Will be inherited by all objects that will need to be rendered.
 * @author Isaac Hershhorn
 * Written to provide a base class for all things that will be displayed to the screen
 * Written referencing https://www.w3schools.com/cpp/cpp_inheritance.asp and other pages in the section for information on inheritance and protected
 * Also referenced https://www.w3schools.com/cpp/cpp_polymorphism.asp and other pages in the section for information on virtual functions and abstract classes
 */
class Sprite
{
    /* Values that should be accessed by classes inheriting this class */
protected:
    /* An array of all possible images for the sprite to display */
    FEHImage *images[SPRITE_MAX_IMAGES];
    /* The array of the current image being displayed */
    int imageIndex;
    void addImages(FEHImage *images[], int imageCount);

public:
    /* A box representing the position and size of the sprite */
    Box hitbox;

    void setPose(Position position);
    void setPose(int x, int y);

    void move(int x, int y);

    virtual void render(int x, int y, int xPix, int yPix);

    /**
     * @brief A base template to allow all sprite based objects to have an update method
     * @author Isaac Hershhorn
     * Written referencing www.w3schools.com/cpp/cpp_abstract_classes.asp
     * TODO figure out parameters
     */
    virtual void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) = 0;

    /**
     * @brief A base template to allow sprites to check if other sprites are avaiable to recieve an item
     * @param direction The direction that the item is being passed in from. 0 is right, 1 is above, 2 is left, and 3 is below.
     * @param item The id of the item being passed in
     * @returns A boolean value representing whether the item can be passed to this sprite
     * @author Isaac Hershhorn
     * Returns false by default so that sprites that can never accept items don't have to implement this method.
     */
    virtual bool canRecieve(int direction, int item)
    {
        return false;
    };

    /**
     * @brief A base template that allows the placer to check if sprites can be overridden
     * @returns Whether the sprite can be overridden
     * @author Isaac Hershhorn
     * Written to allow checking for whether a sprite can be overridden for placing
     */
    virtual bool overridable()
    {
        return true;
    }

    /**
     * @brief Rotates the sprite 90 degrees counter clockwise or sets its rotation
     * @param set The rotation to set the sprite to; 1 is up, 2 is left, 3 is down, 4 is down.
     * @author Isaac Hershhorn
     * Written to allow sprites to be easily and consistently rotated
     * @note Requires sprite images to be ordered as [up, tup, left, tleft, down, tdown, right, tright]
     */
    virtual void rotate(int set = -1)
    {
        switch (set)
        {
        case 1:
            imageIndex = 0;
            break;
        case 2:
            imageIndex = 3;
            break;
        case 3:
            imageIndex = 5;
            break;
        case 4:
            imageIndex = 7;
            break;
        default:
            imageIndex++;
            imageIndex++;
            if (imageIndex > 7)
            {
                imageIndex = 0;
            }
        }
    }

    /**
     * @brief A void that will always run after render
     * @author Isaac Hershhorn
     * Written to allow code to be added to render without altering render
     */
    virtual void extraRender() {}

    /**
     * @brief Renders a preview of the sprite at the current mouse grid position
     * @param cam The camera
     * @author Isaac Hershhorn
     * Written to allow Sprites to be easily and consistently previewed
     * @note Expects sprites to be ordered as [..., current Sprite, preview of current sprites, ...]
     */
    virtual void preview(Camera cam)
    {
        /* Calculate the grid position of the cursor */
        int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
        xPos = xPos / GRID_SIZE;
        int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
        yPos = yPos / GRID_SIZE;

        /* Display the preview */
        imageIndex++;
        setPose(xPos, yPos);
        render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
        imageIndex--;
    }

    virtual void place(Camera cam, Sprite *world[GRID_X][GRID_Y])
    {
        /* Calculate the grid position of the cursor */
        int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
        xPos = xPos / GRID_SIZE;
        int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
        yPos = yPos / GRID_SIZE;

        /* Place current sprite at those grid coordinates */
        world[xPos][yPos] = this;
    }
};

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
    FEHImage *get(string image);
    FEHImage **gets(vector<string> images);
    void load(FEHImage *array[SPRITE_MAX_IMAGES], vector<string> images);
};

/* Define a static image manager to be used for all image management */
static ImageManager im;

/* Define classes to represent different buildings in the game. These classes all extend Sprite */
/**
 * @brief A class to represent an empty point on the world array
 * @author Isaac Hershhorn
 * Written to allow empty spaces to exist on the world array without special handling
 */
class EmptySprite : public Sprite
{
public:
    EmptySprite(int x, int y, Sprite *array[GRID_X][GRID_Y]);

    /**
     * @brief Default constructor for offmap sprites
     * @author Isaac Hershhorn
     * Written to allow empty sprites to be created to rempresent offmap locations
     */
    EmptySprite()
    {
        hitbox.height = 1;
        hitbox.width = 1;
        hitbox.pose.x = 0;
        hitbox.pose.y = 0;
        imageIndex = 0;
    }

    /**
     * @brief Updates the empty sprite by doing nothing
     * @param above The pointer to the sprite above this sprite
     * @param below The pointer to the sprite below this sprite
     * @param left The pointer to the sprite to the left of this sprite
     * @param right The pointer to the sprite to the right of this sprite
     * @author Isaac Hershhorn
     * Written to allow empty sprites to have their .update() function called without extra processing
     */
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}

    /**
     * @brief Renders the empty sprite by doing nothing
     * @param all Parameters for compatibility with base method
     * @author Isaac Hershhorn
     * Written to allow empty sprites to not render, improving performace
     */
    void render(int x, int y, int xPix, int yPix) {}

    void preview(Camera cam) {}
};

/**
 * @brief Stuff
 */
class ConveyorBelt : public Sprite
{
private:
    int heldItem = 0;

public:
    ConveyorBelt()
    {
        im.load(images, {"BeltUp.png", "BeltTransUp.png", "BeltLeft.png", "BeltTransLeft.png", "BeltDown.png", "BeltTransDown.png", "BeltRight.png", "BeltTransRight.png"});
        hitbox.pose.x = 0;
        hitbox.pose.y = 0;
        hitbox.width = 1;
        hitbox.height = 1;
        imageIndex = 0;
    }

    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}
};

class Test : public Sprite
{ // TODO remove
public:
    Test(int x, int y)
    {
        hitbox.pose.x = x;
        hitbox.pose.y = y;
        hitbox.width = 1;
        hitbox.height = 1;
        images[0] = im.get("test.png");
        imageIndex = 0;
    }

    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}
};

/**
 * @brief A class to represent a background
 * @author Isaac Hershhorn
 * Written to allow backgrounds to be represented with the same sprite base class as most other displayed objects
 */
class Background : public Sprite
{
public:
    /**
     * @brief Initializes a new background
     * @param imageName The name of the image the background should display
     * @author Isaac Hershhorn
     * Written to allow backgrounds to be easily created
     */
    Background(string imageName)
    {
        hitbox.pose.x = 0;
        hitbox.pose.y = 0;
        hitbox.width = 100;
        hitbox.height = 100;
        images[0] = im.get(imageName);
        imageIndex = 0;
    }

    /**
     * @brief Updates a background by doing nothing
     * @param all Unused parameters for compatability
     * @author Isaac Hershhorn
     * Written to make backgrounds able to be handled like a normal sprite
     */
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right) {}
};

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
    string items[numItems] = {};
    // The dimensions of an item
    int width = 10, height = 10;

public:
    /** TODO add comment */
    ItemRenderer()
    {
        // Loads all images into images array
        for (int i = 0; i < numItems; i++)
        {
            images[i] = im.get(items[i]);
        }
    }

    /** Add comment */
    void render(int id, int gridx, int gridy, int subgridx, int subgridy, int camGridx, int camGridy, int camPixelx, int camPixely)
    {
        /* Convert grid coordinates to pixel coordinates */
        int renderx = (gridx - camGridx) * GRID_SIZE + subgridx - camPixelx;
        int rendery = (gridy - camGridy) * GRID_SIZE + subgridy - camPixely;
        int w = width * GRID_SIZE;
        int h = height * GRID_SIZE;
        /* Don't render if fully off screen */
        if (renderx + w > 0 && renderx < LCD_WIDTH && rendery + h > 0 && rendery < LCD_HEIGHT)
        {
            /* Push the current image to the frame buffer */
            (*images[id]).Draw(renderx, rendery);
        }
    }
};

/* A static item rendered to be used for all item rendering */
static ItemRenderer itemRenderer = ItemRenderer();

/**
 * @brief Class to create buttons for menus
 * @author Isaac Hershhorn
 * Written to allow buttons to be easily created and used
 */
class Button
{
private:
    // The color of the button and the text
    unsigned int buttonColor, textColor, borderColor;
    // The text for the button to display
    char text[40];
    // Parameters that store button position and dimensions
    int x, y, width, height;
    // Stores whether the button is filled in
    bool fill;
    // Stores the last time of the last time the button was pressed for debounce
    float lastPressedTime = 0;
    // Stores whether the utton should have debounce
    bool doDebounce;
    // Stores whether the button was pressed the last cycle so that a button cannot be pressed consecutively
    bool lastPressed;

public:
    Button(int x, int y, int width, int height, unsigned int buttonColor, char text[], unsigned int textColor, bool fill, unsigned int borderColor = 0xabcfff, bool doDebounce = true);
    bool isPressed(bool allowSingleClickRepeat = false, bool refresh = false);
    void render();
    void setPosition(int x, int y);
    void setDimensions(int width, int height);
};

/* Declare functions used in the code */
void startFrame();
void endFrame();
void updateScreen(FEHImage *background = NULL);
int menu();
void customSleep(unsigned long int ms);
void customSleep(double sec);

/**
 * @brief class for movement of images with acceleration
 * @author Brady Parker
 */
class Imagefall
{
private:
    // floats the varaibles for the change in location in the functions
    float falling_location = 0;
    float falling_velocity = 0;
    float falling_acceleration = 200;
    int xPos;
    int height;
    FEHImage *image;

public:
    // function to render the spot of the object falling
    void falling();
    // Function to add the acceleration
    void acceleration(float time_change);
    Imagefall(int x, int imageHeight, FEHImage *img, float yStart);
};
float totalPlaytime();
void LoadStats();
void SaveStats();
float ObjectivesDone();
int MaterialsRecyled();
// Sets the clicker on the objectives
void clickerOB();
void place();

/* Stores the currently selected sprite to place */
Sprite *selectedItem = new ConveyorBelt();

/* Main program */
int main()
{
    /* Define variables */
    Sprite *world[GRID_X][GRID_Y];
    /* Variables to store the neighbors of a processed object */
    Sprite *above = new EmptySprite();
    Sprite *below = new EmptySprite();
    Sprite *left = new EmptySprite();
    Sprite *right = new EmptySprite();
    Camera cam;
    bool quit = false;
    bool rPressedLast = false, mousePressedLast = false;
    char state = 'g';

    LoadStats();
    sessionStart = TimeNow();

    LCD.SetBackgroundColor(GREEN);

    /* Menu selection and loading/initialization */
    updateScreen();
    switch (menu())
    {
    case 0:
        // TODO add new game code for randomized nodes
        /* Fill the world with empty sprites */
        for (int y = 0; y < GRID_Y; y++)
        {
            for (int x = 0; x < GRID_X; x++)
            {
                EmptySprite(x, y, world);
            }
        }
        break;
    case 1:
        // TODO add load game code
        break;
    default:
        cerr << "Invalid selection on game loading";
        return 1;
    }
    /* Main game loop */
    world[0][0] = new Test(0, 0);
    world[25][25] = new Test(25, 25);
    world[50][50] = new Test(50, 50);
    world[75][75] = new Test(75, 75);
    world[99][99] = new Test(99, 99);
    fps.clear();
    Sprite *offmap = new EmptySprite();
    /**
     * @brief sets the objective button on the game
     * @author Brady Parker
     * sets showing the objectives to true, then calling it and activating inside the game if pressed
     */
    LCD.SetFontScale(.5);
    Button Objective = Button(125, 0, 68, 20, SANDYBROWN, "GOALS", BLACK, true, BLACK);
    Button Pause1MM = Button(10, 160, 80, 60, MEDIUMSPRINGGREEN, "  MAIN MENU", BLACK, true, BLACK);
    Button Pause2R = Button(120, 160, 80, 60, MEDIUMSPRINGGREEN, "   RESUME", BLACK, true, BLACK);
    Button Pause3SQ = Button(230, 160, 80, 60, MEDIUMSPRINGGREEN, " SAVE / QUIT", BLACK, true, BLACK);
    Button Pause4G = Button(10, 130, 300, 20, MEDIUMSPRINGGREEN, "          O  B  J  E  C  T  I  V  E  S ", BLACK, true, BLACK);
    Button Increment1 = Button(190, 70, 20, 20, RED, "", BLACK, true, BLACK);
    Button Increment2 = Button(190, 140, 20, 20, RED, "", BLACK, true, BLACK);
    Button Increment3 = Button(190, 210, 20, 20, RED, "", BLACK, true, BLACK);
    FEHImage *OBJbackground = im.get("FACT.png");
    FEHImage *Logo = im.get("Recycle.png");
    FEHImage *Fill = im.get("landf.png");
    FEHImage *LOGO = im.get("Factorio3.png");
    Imagefall drop11(25, 20, Logo, 0);
    Imagefall drop12(255, 20, Logo, 160);
    Imagefall drop13(20, 20, Logo, 0);
    Imagefall drop14(70, 20, Logo, 140);
    Imagefall drop15(120, 20, Logo, 70);
    Imagefall drop16(170, 20, Logo, 210);
    Imagefall drop17(220, 20, Logo, 160);
    Imagefall drop18(270, 20, Logo, 300);
    bool showObjectives = false;
    float lastSave = 0;
    LCD.SetFontScale(1);
    Sprite *background = new Background("Desert2000.png");
    Sprite *greyOut = new Background("GreyOut.png");
    int goalvar1, goalvar2, goalvar3;
    for (int i = 0; i < 1; i++)
    {
        goalvar1 = Random.RandInt();
        while (goalvar1 < 20 || goalvar1 > 60)
        {
            goalvar1 = Random.RandInt();
        }
    }
    for (int i = 0; i < 1; i++)
    {
        goalvar2 = Random.RandInt();
        while (goalvar2 < 2 || goalvar2 > 5)
        {
            goalvar2 = Random.RandInt();
        }
    }
    for (int i = 0; i < 1; i++)
    {
        goalvar3 = Random.RandInt();
        while (goalvar3 < 10 || goalvar3 > 30)
        {
            goalvar3 = Random.RandInt();
        }
    }

    /* Main loop */
    while (!quit)
    {
        startFrame();
        switch (state)
        {
        case 'g': // Game
            background->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
            /* Process all updates from the world */
            for (int y = 0; y < GRID_Y; y++)
            {
                for (int x = 0; x < GRID_X; x++)
                {
                    /* Check if the sprite is on the edge, if so pass the offmap empty sprite as adjacent instead of the normal adjacent sprite */
                    if (y == 0)
                    {
                        above = offmap;
                    }
                    else
                    {
                        above = world[x][y - 1];
                    }
                    if (y == GRID_Y - 1)
                    {
                        below = offmap;
                    }
                    else
                    {
                        below = world[x][y + 1];
                    }
                    if (x == 0)
                    {
                        left = offmap;
                    }
                    else
                    {
                        left = world[x - 1][y];
                    }
                    if (x == GRID_X - 1)
                    {
                        right = offmap;
                    }
                    else
                    {
                        right = world[x + 1][y];
                    }
                    // Update and render all sprites
                    world[x][y]->update(above, below, left, right);
                    world[x][y]->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
                }
            }

            /* Process player input */
            cam.CameraPan();
            // TODO Process player input for placing items and for pause menu
            selectedItem->preview(cam);
            /* Rotate logic */
            if (Keyboard.isPressed(KEY_R))
            {
                if (!rPressedLast)
                {
                    selectedItem->rotate();
                    rPressedLast = true;
                }
            }
            else
            {
                rPressedLast = false;
            }
            /* Place logic */
            if (screenTouched)
            {
                if (!mousePressedLast)
                {
                    /* Calculate the grid position of the cursor */
                    int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
                    xPos = xPos / GRID_SIZE;
                    int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
                    yPos = yPos / GRID_SIZE;
                    if (world[xPos][yPos]->overridable())
                    {
                        selectedItem->place(cam, world);
                        selectedItem = new ConveyorBelt();
                        mousePressedLast = true;
                    }
                }
            }
            else
            {
                mousePressedLast = false;
            }

            /* Update selectedItem */
            if (Keyboard.isPressed(KEY_0))
            {
                selectedItem = new EmptySprite();
            }
            else if (Keyboard.isPressed(KEY_1))
            {
                selectedItem = new ConveyorBelt();
            }

            LCD.WriteAt(fps.getAverage(), 0, 0); // Writes FPS to the screen

            Objective.render();
            if (Objective.isPressed())
            {
                state = 'o';
            }
            else if (Keyboard.isPressed(KEY_ESCAPE))
            {
                state = 'm';
            }
            break;
        case 'o': // Objectives

            /**
             * @brief Basic cosmetics in the task bar
             * @author Brady Parker
             * Uses clicker to track how many objectives one has done
             * referenced https://www.geeksforgeeks.org/c/bool-in-c/
             */
            OBJbackground->Draw(0, 0);
            LCD.SetFontColor(BISQUE);
            LCD.FillRectangle(100, 0, 120, 240);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(100, 0, 120, 240);
            drop11.acceleration(1.0 / FPS);
            drop11.falling();
            drop12.acceleration(1.0 / FPS);
            drop12.falling();
            LCD.SetFontScale(.5);
            // Objective 1
            LCD.SetFontColor(DARKGOLDENROD);
            LCD.FillRectangle(120, 30, 80, 60);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(120, 30, 80, 60);
            LCD.SetFontColor(WHITE);
            LCD.WriteAt("OBJECTIVE 1", 125, 30);
            LCD.WriteAt("Recycle", 125, 40);
            // finding a random integer for goal
            LCD.WriteAt((goalvar1), 125, 50);
            LCD.WriteAt("Materials", 125, 60);
            LCD.SetFontColor(LIGHTGRAY);
            LCD.FillRectangle(125, 75, 70, 8);

            // Objective 2
            LCD.SetFontColor(DARKGOLDENROD);
            LCD.FillRectangle(120, 100, 80, 60);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(120, 100, 80, 60);
            LCD.SetFontColor(WHITE);
            LCD.WriteAt("OBJECTIVE 2", 125, 100);
            LCD.WriteAt("Find", 125, 110);
            LCD.WriteAt((goalvar2), 125, 120);
            LCD.WriteAt("Landfills", 125, 130);
            LCD.SetFontColor(LIGHTGRAY);
            LCD.FillRectangle(125, 145, 70, 8);

            // Objective 3
            LCD.SetFontColor(DARKGOLDENROD);
            LCD.FillRectangle(120, 170, 80, 60);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(120, 170, 80, 60);
            LCD.SetFontColor(WHITE);
            LCD.WriteAt("OBJECTIVE 3", 125, 170);
            LCD.WriteAt("Place", 125, 180);
            LCD.WriteAt((goalvar3), 125, 190);
            LCD.WriteAt("Belts Down", 125, 200);
            LCD.SetFontColor(LIGHTGRAY);
            LCD.FillRectangle(125, 215, 70, 8);
            LCD.SetFontScale(1);

            // Clicks the rectangle of goals to document and save it
            Increment1.render();
            Increment2.render();
            Increment3.render();
            LCD.SetFontColor(BLACK);
            LCD.FillRectangle(220, 0, 130, 25);
            LCD.SetFontColor(RED);
            LCD.WriteAt(OBJECTSCOMP, 220, 0);
            LCD.SetFontColor(WHITE);
            if (Increment1.isPressed())
            {
                ObjectivesDone();
            }
            else if (Increment2.isPressed())
            {
                ObjectivesDone();
            }
            else if (Increment3.isPressed())
            {
                ObjectivesDone();
            }

            Objective.render();
            if (Objective.isPressed())
            {
                state = 'g';
            }
            break;
        case 'm': // Pause menu
            /* Render the world as a background */
            background->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
            for (int y = 0; y < GRID_Y; y++)
            {
                for (int x = 0; x < GRID_X; x++)
                {
                    world[x][y]->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
                }
            }
            /* Grey out the world */
            greyOut->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);

            // TODO Add buttons and functionality. Should be able to return to main menu, resume, or save and quit. Render buttons over normal world
            LCD.SetFontScale(.5);
            drop13.acceleration(1.0 / FPS);
            drop13.falling();
            drop14.acceleration(1.0 / FPS);
            drop14.falling();
            drop15.acceleration(1.0 / FPS);
            drop15.falling();
            drop16.acceleration(1.0 / FPS);
            drop16.falling();
            drop17.acceleration(1.0 / FPS);
            drop17.falling();
            drop18.acceleration(1.0 / FPS);
            drop18.falling();
            LOGO->Draw(0, -20);
            Pause1MM.render();
            Pause2R.render();
            Pause3SQ.render();
            Pause4G.render();
            LCD.SetFontScale(1);

            if (Pause2R.isPressed())
            {
                state = 'g';
            }
            else if (Pause4G.isPressed())
            {
                state = 'o';
            }
            else if (Pause3SQ.isPressed())
            {
                // save game
                SaveStats();
                quit = true;
            }
            else if (Pause1MM.isPressed())
            {
                SaveStats();
                Sleep(800);
                menu();
                state = 'g';
            }
            break;
        }

        /* Processes that run no matter what state the game is in */
        // this updates the time automaticly and writes them to the file every 10 seconds
        if (TimeNow() - lastSave > 10)
        {
            SaveStats();
            lastSave = TimeNow();
        }

        updateScreen();
        endFrame();
    }
}

/* Function definitions */
/**
 * @brief creates a button that can be pressed and counts how many times
 * @author Brady Parker
 * Noted its just pressed by how many times ran (not exactly 1 so its a float to hold)
 */
void clickerOB()
{
    LCD.SetFontColor(RED);
    LCD.FillCircle(200, 90, 10);
    LCD.FillCircle(200, 160, 10);
    LCD.FillCircle(200, 230, 10);
    LCD.SetFontColor(BLACK);
    LCD.DrawCircle(200, 90, 10);
    LCD.DrawCircle(200, 160, 10);
    LCD.DrawCircle(200, 230, 10);
    LCD.SetFontColor(WHITE);
}

/**
 * @brief returns the total time played
 * @returns returns the total new time played in the game
 * @author Brady Parker
 * Adds the total time played from before and now adds the current time played in game
 */
float totalPlaytime()
{
    float NEWTIMEPLAYED = 0;
    NEWTIMEPLAYED = TIMEPLAYED + (TimeNow() - sessionStart);
    return NEWTIMEPLAYED;
}

/**
 * @brief opens the file with stats and reads them to the varaiables
 * @author Brady Parker
 * The stats include time, objectives, and materials recycled, it makes these as variables
 */
void LoadStats()
{
    FILE *savefile;
    savefile = fopen("REFACTORYSAVE", "r");
    fscanf(savefile, "%f %f % i", &TIMEPLAYED, &OBJECTSCOMP, &MATERIALRCLD);
    fclose(savefile);
}
/**
 * @return returns the integers of objectives completed
 * @author Brady Parker
 */
float ObjectivesDone()
{
    float NEWOBJECTSCOMP = 1.0;
    OBJECTSCOMP = NEWOBJECTSCOMP + OBJECTSCOMP;
    return OBJECTSCOMP;
}
/**
 * @return returns the integer of materials recycled
 * @author Brady Parker
 */
int MaterialsRecycled()
{
    int NEWMATERIALRCLD = 0;
    NEWMATERIALRCLD = MATERIALRCLD + NEWMATERIALRCLD;
    return NEWMATERIALRCLD;
}

/**
 * @brief writes the current statices onto a save file
 * @author Brady Parker
 * takes the full time statitistics and updates it back to the save file that canm be read
 */
void SaveStats()
{
    FILE *savefile;
    savefile = fopen("REFACTORYSAVE", "w");
    fprintf(savefile, "%f %f %i", totalPlaytime(), ObjectivesDone(), MaterialsRecycled());
    fclose(savefile);
}

/**
 * @brief stores an image and makes it fall with an acceleration of 9.8 pixels per second
 * @param x finds the x position
 * @param imageheight counts how many pixels the image will start at the top, origanil cord to draw
 * @param FEHImage imports the image that will be falling
 * @param Ystart brings it back to the top of the Y 0
 * @author Brady Parker
 * */
Imagefall::Imagefall(int x, int imageHeight, FEHImage *img, float Ystart)
{
    xPos = x;
    height = imageHeight;
    image = img;
    falling_location = Ystart;
}
/**
 * @brief adds the acceleration with time change to find velocity at point
 * @param time_change change in time for frames
 * @author Brady Parker
 * Function allows to find the location and velocity at a certain point
 */
void Imagefall::acceleration(float time_change)
{
    falling_velocity = falling_velocity + falling_acceleration * time_change;
    falling_location = falling_location + falling_velocity * time_change;

    if (falling_location > LCD_HEIGHT - height)
    {
        falling_location = 0;
        falling_velocity = 0;
    }
}
/**
 * @brief draws the image based on the falling location and xPos
 * @author Brady Parker
 * Pulls the information from acceleration function to find xPos and falling_location
 */
void Imagefall::falling()
{
    image->Draw(xPos, falling_location);
}

/**
 * @brief function in camera class that implements wasd and arrowkeys to move the gridpoint in the upper left
 * @author Issac Hershorn
 */
void Camera::CameraPan()
{
    // TODO Add checking for moving camera off screen and adjust movement logic
    /*Takes the key input of a capital of lower case and moves the screen that way*/
    if (Keyboard.areAnyPressed({KEY_W, KEY_UP}))
    {
        yPix = yPix + (PanY * GRID_SIZE);
        yPix -= CamMovement;
        /* Make sure the camera can't pan off the screen */
        yPix = max(0, yPix);
        /* Convert to pixel and grid level movement */
        PanY = yPix / GRID_SIZE;
        yPix = yPix % GRID_SIZE;
    }
    if (Keyboard.areAnyPressed({KEY_S, KEY_DOWN}))
    {
        yPix += CamMovement;
        /* Prevent moving offscreen */
        yPix += min(0, (GRID_Y * GRID_SIZE) - (yPix + (GRID_SIZE * PanY)) - LCD_HEIGHT);
        /* Check for movement overflowing from pixel level to grid level */
        PanY += yPix / GRID_SIZE;
        yPix = yPix % GRID_SIZE;
    }
    if (Keyboard.areAnyPressed({KEY_A, KEY_LEFT}))
    {
        xPix = xPix + (PanX * GRID_SIZE);
        xPix -= CamMovement;
        /* Make sure the camera can't pan off the screen */
        xPix = max(0, xPix);
        /* Convert to pixel and grid level movement */
        PanX = xPix / GRID_SIZE;
        xPix = xPix % GRID_SIZE;
    }
    if (Keyboard.areAnyPressed({KEY_D, KEY_RIGHT}))
    {
        xPix += CamMovement;
        /* Prevent moving offscreen */
        xPix += min(0, (GRID_X * GRID_SIZE) - (xPix + (GRID_SIZE * PanX)) - LCD_WIDTH);
        /* Check for movement overflowing from pixel level to grid level */
        PanX += xPix / GRID_SIZE;
        xPix = xPix % GRID_SIZE;
    }
}

/* Sprite function definitions */

/**
 * @brief A function to be used in constructors of sprite based classes to add images to the images array
 * @param images The images to be added to the object's images array
 * @param imageCount The number of images in the passed in images array
 * @author Isaac Hershhorn
 * Written to make writing constructors for daughter classes simpler
 */
void Sprite::addImages(FEHImage *images[], int imageCount)
{
    /* Add passed in images to the sprite's image array up to the max number of stored images */
    for (int i = 0; i < min(SPRITE_MAX_IMAGES, imageCount); i++)
    {
        this->images[i] = images[i];
    }
}

/**
 * @brief Sets the position of the sprite
 * @param position The new position of the sprite
 * @author Isaac Hershhorn
 * Written to allow the position of a sprite to be easily set
 */
void Sprite::setPose(Position position)
{
    hitbox.pose = position;
}

/**
 * @brief Sets the position of the sprite
 * @param x The new x position of the sprite
 * @param y The new y position of the sprite
 * @author Isaac Hershhorn
 * Written to allow the position of a sprite to be easily set
 */
void Sprite::setPose(int x, int y)
{
    hitbox.pose.x = x;
    hitbox.pose.y = y;
}

/**
 * @brief Shifts the sprites position
 * @param x The amount of grid spaces to shift the sprite in the x direction
 * @param y The amount of grid spaces to shift the sprite in the y direction
 * @author Isaac Hershhorn
 * Written to allow sprites to be easily shifted around
 */
void Sprite::move(int x, int y)
{
    hitbox.pose.x += x;
    hitbox.pose.y += y;
}

/**
 * @brief Adds the sprite's current image at the sprite's current location to the frame buffer
 * @param x The grid x position of the upper left of the screen
 * @param y The grid y position of the upper right of the screen
 * @param xPix The x position of the upper left of the screen within the grid space
 * @param yPix The y position of the upper left of the screen within the grid space
 * @author Isaac Hershhorn
 * Written to allow all objects extending sprite to be rendered by just calling object.render(...)
 */
void Sprite::render(int x, int y, int xPix, int yPix)
{
    /* Convert grid coordinates to pixel coordinates */
    int renderx = (hitbox.pose.x - x) * GRID_SIZE - xPix;
    int rendery = (hitbox.pose.y - y) * GRID_SIZE - yPix;
    int w = hitbox.width * GRID_SIZE;
    int h = hitbox.height * GRID_SIZE;
    /* Don't render if fully off screen */
    if (renderx + w > 0 && renderx < LCD_WIDTH && rendery + h > 0 && rendery < LCD_HEIGHT)
    {
        /* Push the current image to the frame buffer */
        (*images[imageIndex]).Draw(renderx, rendery);
    }
    extraRender();
}

/* FEH Image Manager Function Definitions */
/**
 * @brief Returns the pointer to a loaded image or loads the image if it isn't already loaded
 * @param image The filename of the image to be loaded; should include .png
 * @returns A pointer to the requested image
 * @author Isaac Hershhorn
 * Written to allow the image manager to load images and return the pointer to them.
 */
FEHImage *ImageManager::get(string image)
{
    /* If the image isn't already loaded, load it and add it to the images map */
    if (images.find(image) == images.end())
    {
        images[image] = FEHImage();
        images[image].Open(image.c_str());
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
FEHImage **ImageManager::gets(vector<string> images)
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
void ImageManager::load(FEHImage *array[SPRITE_MAX_IMAGES], vector<string> images)
{
    /* Load the images */
    FEHImage **q = gets(images);

    /* Copy the images into the provided array */
    for (int i = 0; i < SPRITE_MAX_IMAGES; i++)
    {
        array[i] = q[i];
    }
}

/* Empty sprite function definitions */
/**
 * @brief Creates an empty sprite instance and adds it to the world array
 * @param x The grid x position of the empty sprite
 * @param y The grid y position of the empty sprite
 * @param array The world array
 * @returns The empty sprite created
 * @author Isaac Hershhorn
 * Written to allow empty sprites to be easily created and added to world array
 * Written referencing https://www.geeksforgeeks.org/cpp/this-pointer-in-c/
 */
EmptySprite::EmptySprite(int x, int y, Sprite *array[GRID_X][GRID_Y])
{
    imageIndex = 0;
    hitbox.width = 1;
    hitbox.height = 1;
    setPose(x, y);
    array[x][y] = this;
}

/* Button function definitions */
/**
 * @brief Creates a button
 * @param x The x pixel position of the button
 * @param y The y pixel position of the button
 * @param width The width in pixels of the button
 * @param height The height in pixels of the button
 * @param buttonColor The color of the button
 * @param text The text contents of the button
 * @param textColor The color of the text
 * @param fill Whether to fill the button in when rendering
 * @param borderColor The color of the button's border. The same as the color of the button by default.
 * @param doDebounce Whether to have debounce on the button
 * @return A new button
 * @author Isaac Hershhorn
 * Written to allow buttons to be easily created
 */
Button::Button(int x, int y, int width, int height, unsigned int buttonColor, char text[], unsigned int textColor, bool fill, unsigned int borderColor, bool doDebounce)
{
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
    this->buttonColor = buttonColor;
    strcpy(this->text, text);
    this->textColor = textColor;
    this->fill = fill;
    this->doDebounce = doDebounce;
    if (borderColor != 0xabcfff)
    {
        this->borderColor = borderColor;
    }
    else
    {
        this->borderColor = buttonColor;
    }
}

/**
 * @brief Returns if the button is currently clicked
 * @param refresh Whether to refresh the screen when checking
 * @return Whether the button is clicked
 * @author Isaac Hershhorn
 * Written to allow buttons to easily check if they are clicked
 */
bool Button::isPressed(bool allowSingleClickRepeat, bool refresh)
{
    // Update the screen if requested
    if (refresh)
    {
        screenTouched = LCD.Touch(&mouseX, &mouseY);
    }
    // Check for debounce
    if (doDebounce && TimeNow() - lastPressedTime < BUTTON_DEBOUNCE)
    {
        return false;
    }
    if (screenTouched)
    {
        // Check if the user is still holding down the mouse after pressing the button and whether that should be allowed to be a new press
        if (!allowSingleClickRepeat && lastPressed)
        {
            return false;
        }
        if (mouseX > x && mouseX < x + width && mouseY > y && mouseY < y + height)
        {
            lastPressedTime = TimeNow();
            lastPressed = true;
            return true;
        }
    }
    lastPressed = false;
    return false;
}

/**
 * @brief Draws the button to the screen buffer
 * @author Isaac Hershhorn
 * Written to allow buttons to be easily rendered
 */
void Button::render()
{
    LCD.SetFontColor(buttonColor);
    if (fill)
    {
        LCD.FillRectangle(x, y, width, height);
    }
    LCD.SetFontColor(borderColor);
    LCD.DrawRectangle(x, y, width, height);
    LCD.SetFontColor(textColor);
    LCD.WriteAt(text, x, y);
}

/**
 * @brief Sets the x and y of the button
 * @param x The new x position
 * @param y The new y position
 * @author Isaac Hershhorn
 * Written to allow the position of buttons to be easily set
 */
void Button::setPosition(int x, int y)
{
    this->x = x;
    this->y = y;
}

/**
 * @brief Sets the width and height of the button
 * @param width The new width of the button
 * @param height The new height of the button
 * @author Isaac Hershhorn
 * Written to allow the dimensions of buttons to be easily set
 */
void Button::setDimensions(int width, int height)
{
    this->width = width;
    this->height = height;
}

/* Other function definitions */
/**
 * @brief Starts a frame. Should always be run at the beginning of a frame before any processing.
 * @author Isaac Hershhorn
 * Written to allow a frame to be easily and consistently started.
 */
void startFrame()
{
    lastTime = TimeNow();
    fps.start();
}

/**
 * @brief Sleeps for a certain amount of time to allow a consistent fps to be mantained. Should be run after all processing for a frame is done.
 * @author Isaac Hershhorn
 * Written to allow frames to be easily and consistently ended while mantaining a constant fps
 */
void endFrame()
{
    float t = (1.0 / FPS) - (TimeNow() - lastTime);
    if (t > 0)
    {
        customSleep(t);
    }
    fps.end();
}

/**
 * @brief Updates the screen and mouse values
 * @author Isaac Hershhorn
 * @param background An optional static background image to be used
 * Written to allow the mouse values to be easily gotten
 */
void updateScreen(FEHImage *background)
{
    screenTouched = LCD.Touch(&mouseX, &mouseY);
    LCD.WriteLine(""); // Resets the cursor position
    LCD.Clear();
    if (background != NULL)
    {
        background->Draw(0, 0);
    }
}

/**
 * @brief Renders the main menu and handles it
 * @returns An integer corresponding to the selected option, 1 if loading and 0 if new game.
 * @author Isaac Hershhorn
 * Written to fully contain menu functionality
 */
int menu()
{
    // Tracks the state of the menu
    char state = 'm';
    /**
     * @brief Uploads new image into the background of the menu
     * @author Brady Parker
     * stock images
     */
    FEHImage *background = im.get("DESERT.png");
    FEHImage *bottle = im.get("BOTTLEIMG.png");
    int x;
    /**
     * @brief uses the randint and finds a pixel in the screen
     * @author Brady Parker
     * finds it whithin 300 and 20 bcs bottle size is 20 by 20, then calls the image
     * drop for each of the 10, some are randomized and some are not
     */
    for (int i = 0; i < 1; i++)
    {
        x = Random.RandInt();
        while (x < 20 || x > 300)
        {
            x = Random.RandInt();
        }
    }
    int y;
    for (int i = 0; i < 1; i++)
    {
        y = Random.RandInt();
        while (y < 20 || y > 300)
        {
            y = Random.RandInt();
        }
    }
    int w;
    for (int i = 0; i < 1; i++)
    {
        w = Random.RandInt();
        while (w < 20 || w > 300)
        {
            w = Random.RandInt();
        }
    }
    int z;
    for (int i = 0; i < 1; i++)
    {
        z = Random.RandInt();
        while (z < 20 || z > 300)
        {
            z = Random.RandInt();
        }
    }
    int p;
    for (int i = 0; i < 1; i++)
    {
        p = Random.RandInt();
        while (p < 20 || p > 300)
        {
            p = Random.RandInt();
        }
    }
    int m;
    for (int i = 0; i < 1; i++)
    {
        m = Random.RandInt();
        while (m < 20 || m > 300)
        {
            m = Random.RandInt();
        }
    }
    Imagefall drop1(x, 20, bottle, 0);
    Imagefall drop2(y, 20, bottle, 250);
    Imagefall drop3(20, 20, bottle, 60);
    Imagefall drop4(w, 20, bottle, 300);
    Imagefall drop5(100, 20, bottle, 25);
    Imagefall drop6(z, 20, bottle, 160);
    Imagefall drop7(200, 20, bottle, 140);
    Imagefall drop8(p, 20, bottle, 225);
    Imagefall drop9(m, 20, bottle, 90);
    Imagefall drop10(290, 20, bottle, 180);

    int width = LCD_WIDTH / 3 + 30;
    Button play = Button(10, 1 * LCD_HEIGHT / 3, width, LCD_HEIGHT / 4, SILVER, "   Play", BLACK, true, BLACK);
    Button stats = Button(LCD_WIDTH / 2 + 10, 1 * LCD_HEIGHT / 3, width, LCD_HEIGHT / 4, SILVER, "   Stats", BLACK, true, BLACK);
    Button instructions = Button(10, 2 * LCD_HEIGHT / 3, width, LCD_HEIGHT / 4, SILVER, "How to play", BLACK, true, BLACK);
    Button credits = Button(LCD_WIDTH / 2 + 10, 2 * LCD_HEIGHT / 3, width, LCD_HEIGHT / 4, SILVER, "  Credits", BLACK, true, BLACK);
    ;
    Button newGame = Button(LCD_WIDTH / 4, 10, LCD_WIDTH / 2, LCD_HEIGHT / 3, SILVER, "  New Game", BLACK, true, BLACK);
    Button load = Button(LCD_WIDTH / 4, LCD_HEIGHT / 2 + 10, LCD_WIDTH / 2, LCD_HEIGHT / 3, SILVER, "  Load Game", BLACK, true, BLACK);

    while (true)
    {
        /**
         * @brief calls for acceleration falling for each drop
         * @author Brady Parker
         */
        background->Draw(0, 0);
        drop1.acceleration(1.0 / FPS);
        drop1.falling();
        drop2.acceleration(1.0 / FPS);
        drop2.falling();
        drop3.acceleration(1.0 / FPS);
        drop3.falling();
        drop4.acceleration(1.0 / FPS);
        drop4.falling();
        drop5.acceleration(1.0 / FPS);
        drop5.falling();
        drop6.acceleration(1.0 / FPS);
        drop6.falling();
        drop7.acceleration(1.0 / FPS);
        drop7.falling();
        drop8.acceleration(1.0 / FPS);
        drop8.falling();
        drop9.acceleration(1.0 / FPS);
        drop9.falling();
        drop10.acceleration(1.0 / FPS);
        drop10.falling();

        startFrame();
        switch (state)
        {
        case 'm':
            // Main menu
            /**
             * @brief Extra cosmetics for the background of the mian menu
             * @author Brady Parker
             * Different font scales and changing all the text to black
             * / Text are in khaki boxes that have a border
             * / update the background to each screen
             */
            LCD.SetFontScale(2);
            LCD.SetFontColor(BLACK);
            LCD.WriteAt("REFACTORY", 55, 0);
            LCD.SetFontScale(1.992);
            LCD.SetFontColor(WHITE);
            LCD.WriteAt("REFACTORY", 62, 2);
            LCD.SetFontScale(1);
            play.render();
            stats.render();
            instructions.render();
            credits.render();
            if (play.isPressed())
            {
                // Select between load game and new game
                updateScreen();
                bool canPress = false;
                while (true)
                {
                    if (screenTouched == false)
                    {
                        canPress = true; // Don't calculate presses until mouse is released
                    }
                    background->Draw(0, 0);
                    load.render();
                    newGame.render();
                    updateScreen();
                    if (load.isPressed() && canPress)
                    {
                        return 1;
                    }
                    else if (newGame.isPressed() && canPress)
                    {
                        return 0;
                    }
                }
            }
            else if (stats.isPressed())
            {
                state = 's';
            }
            else if (instructions.isPressed())
            {
                state = 'i';
            }
            else if (credits.isPressed())
            {
                state = 'c';
            }
            break;
        case 's':
            // Stats
            LCD.SetFontScale(.5);
            LCD.SetFontColor(DARKKHAKI);
            LCD.ScaleColor(DARKKHAKI, .2f);
            LCD.FillRectangle(1, 2, 316, 40);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(1, 2, 316, 40);
            LCD.Write("Playtime: ");
            // pulls the total play time for return and divides for 60 for minutes
            LCD.Write(totalPlaytime() / 60);
            LCD.Write(" min");
            LCD.WriteLine("");
            LCD.Write("Objectives Completed: ");
            LCD.Write(OBJECTSCOMP);
            LCD.WriteLine("");
            LCD.Write("Material Recycled: ");
            LCD.Write(MaterialsRecycled());
            LCD.Write(" lbs");
            LCD.SetFontScale(1);
            if (Keyboard.isPressed(KEY_ESCAPE))
            {
                state = 'm';
            }
            LCD.SetFontColor(WHITE);
            break;
        case 'i':
            // Instructions
            LCD.SetFontColor(DARKKHAKI);
            LCD.ScaleColor(DARKKHAKI, .2f);
            LCD.FillRectangle(1, 2, 316, 138);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(1, 2, 316, 138);
            LCD.SetFontScale(.5);
            LCD.WriteLine("Your goal is process waste into usable products.");
            LCD.WriteLine("Pan the camera with wasd or arrow keys.");
            LCD.WriteLine("Use the number keys to select a structure and click to place.");
            LCD.WriteLine("Click the goal button to located objectives, store them by clicking the red circle on each one");
            LCD.SetFontColor(WHITE);
            LCD.SetFontScale(1);
            if (Keyboard.isPressed(KEY_ESCAPE))
            {
                state = 'm';
            }
            LCD.SetFontColor(WHITE);
            break;
        case 'c':
            // Credits
            LCD.SetFontColor(DARKKHAKI);
            LCD.ScaleColor(DARKKHAKI, .2f);
            LCD.FillRectangle(1, 2, 316, 118);
            LCD.SetFontColor(BLACK);
            LCD.DrawRectangle(1, 2, 316, 118);
            LCD.SetFontScale(.5);
            LCD.WriteLine("A game by");
            LCD.WriteLine("Isaac Hershhhorn and Brady Parker");
            LCD.WriteLine("Images From _____");
            LCD.WriteLine("Code created referencing FEH SPD Simulator Docs");
            LCD.SetFontScale(1);
            if (Keyboard.isPressed(KEY_ESCAPE))
            {
                state = 'm';
            }
            LCD.SetFontColor(WHITE);
            break;
        }
        endFrame();
        updateScreen();
    }
}

/**
 * @brief A custom sleep command with higher accuracy that won't call LCD.update() on every cycle
 * @param ms Number of ms to sleep for
 * @author Isaac Hershhorn
 * Written to allow for sleeping with more accuracy and sleeping without calling LCD.update()
 */
void customSleep(unsigned long int ms)
{
    unsigned long int t = TimeNowMSec();
    while (TimeNowMSec() - t < ms)
    {
    }
}

/**
 * @brief A custom sleep command with higher accuracy that won't call LCD.update() on every cycle
 * @param sec Number of sec to sleep for
 * @author Isaac Hershhorn
 * Written to allow for sleeping with more accuracy and sleeping without calling LCD.update()
 */
void customSleep(double sec)
{
    customSleep((unsigned long int)(sec * 1000));
}