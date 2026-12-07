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
float scorePerMin = 0;
float MAXPOINTS = 3000;
bool gameCompleted = false;

bool obj1=false, obj2=false, obj3=false;
int beltsDown=0;