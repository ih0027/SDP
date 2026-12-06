#pragma once

#include <FEHKeyboard.h>
#include <unordered_map>

/**
 * @brief A class that contains commonly used custom keyboard functions
 * @author Isaac Hershhorn
 * Written referencing https://www.geeksforgeeks.org/cpp/unordered_map-in-cpp-stl/
 */
class KeyboardWrapper{
    private:
        /* Stores the status of tracked keys */
        std::unordered_map<Key, bool> pressedKeys;
    public: 
        bool keyNewPressed(Key key);
};