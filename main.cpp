#include "FEHLCD.h"

int main()
{
    LCD.WriteLine("Hello World!");
    LCD.WriteLine("This sure is a line alright.");
    LCD.WriteLine("This is a test line");
    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}