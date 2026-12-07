#pragma once 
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
/* The number of landfills in the game */
#define NUM_LANDFILLS 5

/* Define global varibles (referencing __) */
/** @brief Time used for tracking fps  */
extern float lastTime;
/** @brief Variables for storing mouse position */
extern int mouseX, mouseY;
/** Stores whether the screen is currently touched */
extern bool screenTouched;
/** TIMEPLAYED variable for the save file */
extern float TIMEPLAYED;
/**Tracks the objectives completed*/
extern float OBJECTSCOMP;
/**Track the materials recycled */
extern int MATERIALRCLD;
/**time when started the game again */
extern float TIMESINCE;
extern float sessionStart;
extern float scorePerMin;
extern float MAXPOINTS;
extern bool gameCompleted;

/* Constants for tracking objectives*/
extern bool obj1, obj2, obj3;
extern int beltsDown;