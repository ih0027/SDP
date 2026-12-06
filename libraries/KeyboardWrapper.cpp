#include <KeyboardWrapper.h>

using namespace std;

/**
 * @brief A function for returning if a key was newly pressed since last update
 * @param key The key to test
 * @returns Whether the key went from unpressed to pressed since last update
 * @author Isaac Hershhorn
 * Written to turn a common action into a function 
 */
bool KeyboardWrapper::keyNewPressed(Key key){
    if(Keyboard.isPressed(key)){
        if(pressedKeys[key]){
            return false;
        }
        pressedKeys[key] = true;
        return true;
    } else {
        pressedKeys[key] = false;
        return false;
    }
}