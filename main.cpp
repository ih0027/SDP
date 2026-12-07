/* Include simulator libraries */
#include "FEHKeyboard.h"
#include "FEHRandom.h"
/* Include custom libraries */
#include <ImageManager.h>
#include <Camera.h>
#include <Sprite.h>
#include <EmptySprite.h>
#include <Button.h>
#include <Background.h>
#include <ConveyorBelt.h>
#include <LeftCurvedBelt.h>
#include <RightCurvedBelt.h>
#include <Shared.h>
#include <Sources.h>
#include "Delivery.h"
#include "Producers.h"

// TODO Remove this
#include <utils.cpp>

/* Debug variables */
FPSLog fps;

using namespace std;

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
int MaterialsRecycled();
// Sets the clicker on the objectives
void clickerOB();
void save(Sprite *world[GRID_X][GRID_Y]);
bool load(Sprite *world[GRID_X][GRID_Y]);
Sprite *preparePlace(int rotation, int lastPlaced);

/* Stores the currently selected sprite to place */
Sprite *selectedItem = new ConveyorBelt();

void randomImagePlacementTrash(FEHImage *image, int amountplace, Camera cam);
void randomImagePlacementFactory(FEHImage *image, int amountplace, Camera cam);
int trashX[10];
int trashY[10];
int factoryx[10];
int factoryy[10];
void gamefinishpopup(FEHImage *image, float time, int materials, float objectives);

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
    int rotation = 1, lastPlaced = 0, lastLastPlaced = 0;
    Position lastPlacedPose, lastlastPlacedPose;
    lastPlacedPose.x = -1;
    lastPlacedPose.y = -1;
    lastlastPlacedPose.x = -1;
    lastlastPlacedPose.y = -1;
    int selectedBeltVarient = 0;
    Position landfillPoses[NUM_LANDFILLS];

    sessionStart = TimeNow();
    int goalvar1, goalvar2, goalvar3;

    goalvar1 = (int)(Random.RandInt()/ 32767.0 * 1000 + 1000);
    goalvar2 = (int)(Random.RandInt()/ 32767.0 * 1000 + 1000);
    goalvar3 = (int)(Random.RandInt()/ 32767.0 * 100 + 100);


    LCD.SetBackgroundColor(GREEN);

    /* Menu selection and loading/initialization */
    updateScreen();
    switch (menu())
    {
    case 1:
        // Try to load, if there is no save go to new game
        if (load(world))
        {
            LoadStats();
            break;
        }
    case 0:
        // TODO add new game code for randomized nodes
        /* Fill the world with empty sprites */
        for (int y = 0; y < GRID_Y; y++)
        {
            for (int x = 0; x < GRID_X; x++)
            {
                new EmptySprite(x, y, world);
            }
        }
        /* Randomly place landfills */
        for (int i = 0; i < NUM_LANDFILLS; i++)
        {
            landfillPoses[i] = {(int)(Random.RandInt() / 32767.0 * 98 + 1), (int)(Random.RandInt() / 32767.0 * 98 + 1)};
            world[landfillPoses[i].x][landfillPoses[i].y] = new Garbage(true);
            world[landfillPoses[i].x][landfillPoses[i].y]->setPose(landfillPoses[i]);
            world[landfillPoses[i].x + 1][landfillPoses[i].y] = new Garbage(false);
            world[landfillPoses[i].x][landfillPoses[i].y + 1] = new Garbage(false);
            world[landfillPoses[i].x + 1][landfillPoses[i].y + 1] = new Garbage(false);
        }
        /* Place the delivery */
        delete world[49][49];
        delete world[50][49];
        delete world[49][50];
        delete world[50][50];
        world[49][49] = new Delivery(true, false);
        world[49][49]->setPose(49, 49);
        world[50][49] = new Delivery(false, false);
        world[49][50] = new Delivery(false, false);
        world[50][50] = new Delivery(false, true);
        /* Reset stats */
        TIMEPLAYED = 0;
        OBJECTSCOMP = 0;
        MATERIALRCLD = 0;
        break;
    default:
        cerr << "Invalid selection on game loading";
        return 1;
    }
    fps.clear();
    Sprite *offmap = new EmptySprite();
    /**
     * @brief sets the objective button on the game
     * @author Brady Parker
     * sets showing the objectives to true, then calling it and activating inside the game if pressed
     */
    LCD.SetFontScale(.5);
    Button Objective = Button(125, 0, 68, 30, SANDYBROWN, "GOALS", BLACK, true, BLACK);
    FEHImage *Monkey = im.get("Yes.png");
    Button Pause1MM = Button(10, 160, 80, 60, MEDIUMSPRINGGREEN, "  MAIN MENU", BLACK, true, BLACK);
    Button Pause2R = Button(120, 160, 80, 60, MEDIUMSPRINGGREEN, "   RESUME", BLACK, true, BLACK);
    Button Pause3SQ = Button(230, 160, 80, 60, MEDIUMSPRINGGREEN, " SAVE / QUIT", BLACK, true, BLACK);
    Button Pause4G = Button(10, 130, 300, 20, MEDIUMSPRINGGREEN, "          O  B  J  E  C  T  I  V  E  S ", BLACK, true, BLACK);
    FEHImage *completion = im.get("Completion.png");
    Button Increment1 = Button(190, 70, 20, 20, RED, "", BLACK, true, BLACK);
    Button Increment2 = Button(190, 140, 20, 20, RED, "", BLACK, true, BLACK);
    Button Increment3 = Button(190, 210, 20, 20, RED, "", BLACK, true, BLACK);
    FEHImage *Trash = im.get("landf.png");
    FEHImage *Factory = im.get("Designer (8).png");
    FEHImage *OBJbackground = im.get("FACT.png");
    FEHImage *Logo = im.get("Recycle.png");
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

    /* Main loop */
    while (!quit)
    {
        startFrame();
        switch (state)
        {
        case 'g': // Game
            /* Check objective status */
            if (!obj1 && goalvar1 <= MaterialsRecycled())
            {
                obj1 = true;
                ObjectivesDone();
            }
            if (!obj2 && goalvar2 <= (int)scorePerMin)
            {
                obj2 = true;
                ObjectivesDone();
            }
            if (!obj3 && goalvar3 <= beltsDown)
            {
                obj3 = true;
                ObjectivesDone();
            }

            background->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
            // calls the lanfills to be randomly placeed in the map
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
                }
            }

            /* Render all sprites in the world array */
            for (int y = 0; y < GRID_Y; y++)
            {
                for (int x = 0; x < GRID_X; x++)
                {
                    world[x][y]->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
                }
            }

            /* Render queued items */
            itemRenderer.blitz();

            /* Process player input */
            cam.CameraPan();
            // TODO Process player input for placing items and for pause menu
            selectedItem->preview(cam);
            /* Rotate logic */
            if (keyboardUtil.keyNewPressed(KEY_R))
            {
                rotation++;
                if (rotation > 4)
                {
                    rotation = 1;
                }
                selectedItem->rotate(rotation);
            }

            // TODO Remove
            if (keyboardUtil.keyNewPressed(KEY_Y))
            {
                int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
                xPos = xPos / GRID_SIZE;
                xPos = max(0, xPos);
                xPos = min(99, xPos);
                int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
                yPos = max(0, yPos);
                yPos = min(99, yPos);
                yPos = yPos / GRID_SIZE;
                world[xPos][yPos]->recieve(1);
            }
            /* Place logic */
            if (screenTouched)
            {
                /* Calculate the grid position of the cursor */
                int xPos = cam.xPix + mouseX + cam.PanX * GRID_SIZE;
                xPos = xPos / GRID_SIZE;
                int yPos = cam.yPix + mouseY + cam.PanY * GRID_SIZE;
                yPos = yPos / GRID_SIZE;
                /* Prevent placing in the same place repeatedly */
                if (!mousePressedLast || lastPlacedPose.x != xPos || lastPlacedPose.y != yPos)
                {

                    if (world[xPos][yPos]->overridable())
                    {
                        /* Support for drag to place belts */
                        if (mousePressedLast && lastPlaced == 1 && selectedItem->id() == 1)
                        {
                            /* Adjust current placed belt rotation */
                            if (xPos > lastPlacedPose.x)
                            {
                                selectedItem->rotate(4);
                            }
                            else if (xPos < lastPlacedPose.x)
                            {
                                selectedItem->rotate(2);
                            }
                            else if (yPos > lastPlacedPose.y)
                            {
                                selectedItem->rotate(3);
                            }
                            else if (yPos < lastPlacedPose.y)
                            {
                                selectedItem->rotate(1);
                            }

                            /* Adjust the last placed belt rotation if needed */
                            if (lastLastPlaced != 1)
                            {
                                if (xPos > lastPlacedPose.x)
                                {
                                    world[lastPlacedPose.x][lastPlacedPose.y]->rotate(4);
                                }
                                else if (xPos < lastPlacedPose.x)
                                {
                                    world[lastPlacedPose.x][lastPlacedPose.y]->rotate(2);
                                }
                                else if (yPos > lastPlacedPose.y)
                                {
                                    world[lastPlacedPose.x][lastPlacedPose.y]->rotate(3);
                                }
                                else if (yPos < lastPlacedPose.y)
                                {
                                    world[lastPlacedPose.x][lastPlacedPose.y]->rotate(1);
                                }
                            }
                            else
                            {
                                /* Make the last placed curved if needed */
                                /* If in a straight line no need to adjust */
                                if (!(xPos == lastPlacedPose.x && lastPlacedPose.x == lastlastPlacedPose.x || yPos == lastPlacedPose.y && lastPlacedPose.y == lastlastPlacedPose.y))
                                {
                                    /* Adjust the last placed to the required curved to continue the line */
                                    delete world[lastPlacedPose.x][lastPlacedPose.y]; // Clear memory to prevent memory leak
                                    /* */
                                    // Moving Vertically; Turning Horizontally
                                    if (xPos > lastPlacedPose.x && lastlastPlacedPose.y > lastPlacedPose.y)
                                    {
                                        // Moving Up, Turning Right
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new RightCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(4);
                                    }
                                    else if (xPos < lastPlacedPose.x && lastlastPlacedPose.y > lastPlacedPose.y)
                                    {
                                        // Moving Up, Turning Left
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new LeftCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(2);
                                    }
                                    else if (xPos < lastPlacedPose.x && lastlastPlacedPose.y < lastPlacedPose.y)
                                    {
                                        // Moving Down, Turning Left
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new RightCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(2);
                                    }
                                    else if (xPos > lastPlacedPose.x && lastlastPlacedPose.y < lastPlacedPose.y)
                                    {
                                        // Moving Down, Turning Right
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new LeftCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(4);
                                    }

                                    // Moving Horizontally; Turning Vertically
                                    else if (yPos < lastPlacedPose.y && lastlastPlacedPose.x < lastPlacedPose.x)
                                    {
                                        // Moving Right, Turning Up
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new LeftCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(1);
                                    }
                                    else if (yPos > lastPlacedPose.y && lastlastPlacedPose.x < lastPlacedPose.x)
                                    {
                                        // Moving Right, Turning Down
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new RightCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(3);
                                    }
                                    else if (yPos < lastPlacedPose.y && lastlastPlacedPose.x > lastPlacedPose.x)
                                    {
                                        // Moving Left, Turning Up
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new RightCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(1);
                                    }
                                    else if (yPos > lastPlacedPose.y && lastlastPlacedPose.x > lastPlacedPose.x)
                                    {
                                        // Moving Left, Turning Down
                                        world[lastPlacedPose.x][lastPlacedPose.y] = new LeftCurvedBelt();
                                        world[lastPlacedPose.x][lastPlacedPose.y]->rotate(3);
                                    }
                                    world[lastPlacedPose.x][lastPlacedPose.y]->setPose(lastPlacedPose);
                                }
                            }
                        }
                        lastLastPlaced = lastPlaced;
                        lastPlaced = selectedItem->id();
                        delete world[xPos][yPos]; // Clear memory to prevent memory leak
                        selectedItem->place(cam, world);
                        mousePressedLast = true;
                        lastlastPlacedPose = lastPlacedPose;
                        lastPlacedPose.x = xPos;
                        lastPlacedPose.y = yPos;
                        selectedItem = preparePlace(rotation, lastPlaced);
                    }
                }
            }
            else
            {
                mousePressedLast = false;
                lastLastPlaced = 0;
                lastPlaced = 0;
            }

            /* Update selectedItem */
            if (Keyboard.isPressed(KEY_0))
            {
                delete selectedItem;
                selectedItem = new EmptySprite();
                selectedItem->rotate(rotation);
            }
            else if (keyboardUtil.keyNewPressed(KEY_1))
            {
                /* Cycle through conveyor belts */
                if (selectedItem->id() == 1)
                {
                    delete selectedItem;
                    selectedItem = new LeftCurvedBelt();
                }
                else if (selectedItem->id() == 2)
                {
                    delete selectedItem;
                    selectedItem = new RightCurvedBelt();
                }
                else
                {
                    delete selectedItem;
                    selectedItem = new ConveyorBelt();
                }
                selectedItem->rotate(rotation);
            }
            else if (keyboardUtil.keyNewPressed(KEY_2))
            {
                if (selectedItem->id() == 4)
                {
                    delete selectedItem;
                    selectedItem = new MetalSource();
                }
                else if (selectedItem->id() == 5)
                {
                    delete selectedItem;
                    selectedItem = new GlassSource();
                }
                else
                {
                    delete selectedItem;
                    selectedItem = new PlasticSource();
                }
                selectedItem->rotate(rotation);
            }
            else if (keyboardUtil.keyNewPressed(KEY_3))
            {
                if (selectedItem->id() == 10)
                {
                    delete selectedItem;
                    selectedItem = new MetalSmelter();
                }
                else if (selectedItem->id() == 11)
                {
                    delete selectedItem;
                    selectedItem = new GlassSmelter();
                }
                else
                {
                    delete selectedItem;
                    selectedItem = new PlasticSmelter();
                }
            }
            else if (keyboardUtil.keyNewPressed(KEY_4))
            {
                if (selectedItem->id() == 20)
                {
                    delete selectedItem;
                    selectedItem = new MetalPlasticProducer();
                }
                else if (selectedItem->id() == 21)
                {
                    delete selectedItem;
                    selectedItem = new GlassPlasticProducer();
                }
                else
                {
                    delete selectedItem;
                    selectedItem = new MetalGlassProducer();
                }
            }
            else if (keyboardUtil.keyNewPressed(KEY_5))
            {
                delete selectedItem;
                selectedItem = new FinalProducer();
            }
            LCD.WriteAt(scorePerMin, 0, 0); // Writes produced per second to the screen

            Objective.render();
            Monkey->Draw(120, -10);
            if (Objective.isPressed())
            {
                state = 'o';
            }
            else if (Keyboard.isPressed(KEY_ESCAPE))
            {
                state = 'm';
            }

            // Checks to see if maxpoints has been completed then brings the pop up
            if (scorePerMin >= MAXPOINTS && !gameCompleted)
            {
                gameCompleted = true;
                SaveStats();
                state = 'p';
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
            LCD.WriteAt("Reach", 125, 110);
            LCD.WriteAt((goalvar2), 125, 120);
            LCD.WriteAt("Points", 125, 130);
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
            if (obj1)
            {
                Increment1.setColor(GREEN);
            }
            if (obj2)
            {
                Increment2.setColor(GREEN);
            }
            if (obj3)
            {
                Increment3.setColor(GREEN);
            }
            Increment1.render();
            Increment2.render();
            Increment3.render();
            LCD.SetFontColor(BLACK);
            LCD.FillRectangle(220, 0, 130, 25);
            LCD.SetFontColor(RED);
            LCD.WriteAt(OBJECTSCOMP, 220, 0);
            LCD.SetFontColor(WHITE);

            Objective.render();
            Monkey->Draw(120, -10);
            if (Objective.isPressed())
            {
                state = 'g';
            }
            break;
        case 'm': // Pause menu
            /* Render the world as a backgrosund */
            background->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
            for (int y = 0; y < GRID_Y; y++)
            {
                for (int x = 0; x < GRID_X; x++)
                {
                    world[x][y]->render(cam.PanX, cam.PanY, cam.xPix, cam.yPix);
                }
            }
            itemRenderer.blitz();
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
                save(world);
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
        case 'p':
            // game finish popup when completing points per minute
            gamefinishpopup(completion, totalPlaytime(), MATERIALRCLD, OBJECTSCOMP);
            if (Keyboard.isPressed(KEY_ESCAPE))
            {
                state = 'm';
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
 * @brief finds a random position in the map to draw an object
 * @param amountplace find how many are generated and places that many
 * @author Brady Parker
 * This uses divisions to find the remainder to make sure it will be located in the map then places it at those x and y cords
 */
void randomImagePlacementTrash(FEHImage *image, int amountplace, Camera cam)
{
    int x, y;
    for (int i = 0; i < amountplace; i++)
    {
        x = (trashX[i] - cam.PanX) * GRID_SIZE - cam.xPix;
        y = (trashY[i] - cam.PanY) * GRID_SIZE - cam.yPix;

        image->Draw(x, y);
    }
}

/**
 * @brief pop up for game completion
 * @param image lets you upload an image for the background
 * @param time pulls the time for the save file and writes how long the game is played
 * @param materials pulls the amount of materials and puts it onto the screen
 * @param objectives pulls how many objectives and puts it onto the screen
 * @author Brady Parker
 * Lets you return back to the main menu after the popup
 */
void gamefinishpopup(FEHImage *image, float time, int materials, float objectives)
{
    image->Draw(0, 0);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(60, 180, 200, 60);
    LCD.SetFontColor(ORANGE);
    LCD.DrawRectangle(60, 180, 200, 60);
    LCD.SetFontScale(.5);
    LCD.WriteAt("TIME PLAYED", 65, 185);
    LCD.WriteAt(time, 205, 185);
    LCD.WriteAt("MATERIALS RECYCLED", 65, 200);
    LCD.WriteAt(materials, 205, 200);
    LCD.WriteAt("OBJECTIVES COMPLETED", 65, 215);
    LCD.WriteAt(objectives, 205, 215);
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1);
}
void randomImagePlacementFactory(FEHImage *image, int amountplace, Camera cam)
{
    int x, y;
    for (int i = 0; i < amountplace; i++)
    {
        x = (factoryx[i] - cam.PanX) * GRID_SIZE - cam.xPix;
        y = (factoryy[i] - cam.PanY) * GRID_SIZE - cam.yPix;
        image->Draw(x, y);
    }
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
    // int NEWMATERIALRCLD = 0;
    // NEWMATERIALRCLD = MATERIALRCLD + NEWMATERIALRCLD;
    return MATERIALRCLD;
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
    float SaveWorldx(float x);
    float SaveWorldy(float y);
    fprintf(savefile, "%f %f %i", totalPlaytime(), OBJECTSCOMP, MaterialsRecycled());
    fclose(savefile);
}
float SaveWorldx(float x)
{
    float xcord;
    return xcord;
}
float SaveWorldy(float y)
{
    float ycord;
    return ycord;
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
    int width = LCD_WIDTH / 3 + 12;
    Button play = Button(10 + 7, 1 * LCD_HEIGHT / 3 + 14, width, LCD_HEIGHT / 4 - 10, SILVER, "   Play", BLACK, true, BLACK);
    Button stats = Button(LCD_WIDTH / 2 + 17, 1 * LCD_HEIGHT / 3 + 14, width, LCD_HEIGHT / 4 - 10, SILVER, "   Stats", BLACK, true, BLACK);
    Button instructions = Button(20, 2 * LCD_HEIGHT / 3 + 18, width, LCD_HEIGHT / 4 - 23, SILVER, "How to", BLACK, true, BLACK);
    Button credits = Button(LCD_WIDTH / 2 + 20, 2 * LCD_HEIGHT / 3 + 18, width, LCD_HEIGHT / 4 - 23, SILVER, "  Credits", BLACK, true, BLACK);
    ;
    Button newGame = Button(LCD_WIDTH / 4 + 4, 10, LCD_WIDTH / 2 - 2, LCD_HEIGHT / 3 + 20, SILVER, "  New Game", BLACK, true, BLACK);
    Button load = Button(LCD_WIDTH / 4 + 4, LCD_HEIGHT / 2 + 10, LCD_WIDTH / 2 - 2, LCD_HEIGHT / 3 + 20, SILVER, "  Load Game", BLACK, true, BLACK);
    FEHImage *STATS = im.get("Stats.png");
    FEHImage *PLAY = im.get("Play.png");
    FEHImage *Credit = im.get("Designer (2).png");
    FEHImage *HTP = im.get("Designer (1) (1).png");
    FEHImage *Refact = im.get("REfactory.png");
    FEHImage *LoadGame = im.get("LoadGame.png");
    FEHImage *NewGame = im.get("NewGame.png");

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
            LCD.WriteAt("", 55, 0);
            LCD.SetFontScale(1.992);
            LCD.SetFontColor(WHITE);
            LCD.WriteAt("", 62, 2);
            LCD.SetFontScale(1);
            play.render();
            stats.render();
            instructions.render();
            credits.render();
            Refact->Draw(0, -60);
            STATS->Draw(LCD_WIDTH / 2 + 10, 1 * LCD_HEIGHT / 3);
            PLAY->Draw(10, 1 * LCD_HEIGHT / 3);
            Credit->Draw(LCD_WIDTH / 2 + 10, 2 * LCD_HEIGHT / 3);
            HTP->Draw(10, 2 * LCD_HEIGHT / 3);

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
                    LCD.SetFontColor(PERU);
                    LCD.FillRectangle(80, 8, LCD_WIDTH / 2 + 4, LCD_HEIGHT / 3 + 31);
                    LCD.FillRectangle(80, 128, LCD_WIDTH / 2 + 4, LCD_HEIGHT / 3 + 31);

                    LoadGame->Draw(82, 130);
                    NewGame->Draw(82, 10);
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
            LCD.WriteLine("Your goal is process waste into usable products and deliver those products to the center.");
            LCD.WriteLine("Pan the camera with wasd or arrow keys.");
            LCD.WriteLine("Use the number keys to select a structure and click to place.");
            LCD.WriteLine("Key 1 cycles through conveyor belts.");
            LCD.WriteLine("Key 2 cycles through raw material processing.");
            LCD.WriteLine("Key 3 cycles through level 1 production.");
            LCD.WriteLine("Key 4 cycles through level 2 production.");
            LCD.WriteLine("Key 0 allows you to delete buildings.");
            LCD.WriteLine("Click the goal button to show objectives");
            LCD.WriteLine("Your score is displayed in the upper left.");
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
            LCD.WriteLine("Some images generated by ChatGPT and Copilot");
            LCD.WriteLine("Code created referencing FEH SPD Simulator Docs, w3schools, and geeksforgeeks.");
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

/**
 * @brief A command to prepare a new selectedSprite after the current one is placed
 * @param rotation The rotation of the last placed sprite
 * @param lastPlaced The id of the last placed sprite
 * @returns A newly created sprite of the same type and rotation of the last placed sprite
 * @author Isaac Hershhorn
 * Written to allow code run after placement to be moved out of the main function
 */
Sprite *preparePlace(int rotation, int lastPlaced)
{
    Sprite *newSprite;
    switch (lastPlaced)
    {
    case (0):
        newSprite = new EmptySprite();
        break;
    case (1):
        newSprite = new ConveyorBelt();
        beltsDown++;
        break;
    case (2):
        newSprite = new LeftCurvedBelt();
        beltsDown++;
        break;
    case (3):
        newSprite = new RightCurvedBelt();
        beltsDown++;
        break;
    case (4):
        newSprite = new PlasticSource();
        break;
    case (5):
        newSprite = new MetalSource();
        break;
    case (6):
        newSprite = new GlassSource();
        break;
    case (10):
        newSprite = new PlasticSmelter();
        break;
    case (11):
        newSprite = new MetalSmelter();
        break;
    case (12):
        newSprite = new GlassSmelter();
        break;
    case (20):
        newSprite = new MetalGlassProducer();
        break;
    case (21):
        newSprite = new MetalPlasticProducer();
        break;
    case (22):
        newSprite = new GlassPlasticProducer();
        break;
    case (30):
        newSprite = new FinalProducer();
        break;
    }
    newSprite->rotate(rotation);
    return newSprite;
}

/**
 * @brief Saves the world to a file
 * @param world The world to save
 * @author Isaac Hershhorn
 * Written to allow saving the game
 */
void save(Sprite *world[GRID_X][GRID_Y])
{
    FILE *fptr = fopen("game.sav", "wb");
    if (fptr == NULL)
    {
        throw;
    }
    for (int y = 0; y < GRID_Y; y++)
    {
        for (int x = 0; x < GRID_X; x++)
        {
            world[x][y]->toFile(fptr);
        }
    }
    fclose(fptr);
}

/**
 * @brief Loads the game
 * @param world The world to load into
 * @returns Whether the load was successful
 * @author Isaac Hershhorn
 * Written to allow loading of the game
 */
bool load(Sprite *world[GRID_X][GRID_Y])
{
    FILE *fptr = fopen("game.sav", "rb");
    if (fptr == NULL)
    {
        fclose(fptr);
        return false;
    }
    int id;
    bool b;
    for (int y = 0; y < GRID_Y; y++)
    {
        for (int x = 0; x < GRID_X; x++)
        {
            fread(&id, sizeof(int), 1, fptr);
            cout << x << " " << y << " " << id << endl;
            switch (id)
            {
            case 1:
                world[x][y] = new ConveyorBelt();
                break;
            case -2:
                fread(&b, sizeof(b), 1, fptr);
                world[x][y] = new Delivery(b, false);
                break;
            case 0:
                world[x][y] = new EmptySprite();
                break;
            case 2:
                world[x][y] = new LeftCurvedBelt();
                break;
            case 3:
                world[x][y] = new RightCurvedBelt();
                break;
            case 10:
                world[x][y] = new PlasticSmelter();
                break;
            case 11:
                world[x][y] = new MetalSmelter();
                break;
            case 12:
                world[x][y] = new GlassSmelter();
                break;
            case 20:
                world[x][y] = new MetalGlassProducer();
                break;
            case 21:
                world[x][y] = new MetalPlasticProducer();
                break;
            case 22:
                world[x][y] = new GlassPlasticProducer();
                break;
            case 30:
                world[x][y] = new FinalProducer();
                break;
            case -1:
                fread(&b, sizeof(b), 1, fptr);
                world[x][y] = new Garbage(b);
                break;
            case 4:
                world[x][y] = new PlasticSource();
                break;
            case 5:
                world[x][y] = new MetalSource();
                break;
            case 6:
                world[x][y] = new GlassSource();
                break;
            }
            world[x][y]->fromFile(fptr);
            world[x][y]->setPose(x, y);
        }
    }
    fclose(fptr);
    return true;
}