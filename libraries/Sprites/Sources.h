#pragma once

#include <Sprite.h>

/**
 * @brief An object to represent garbage sources
 * @author Isaac Hershhorn
 */
class Garbage : public Sprite
{
private:
    // Whether the object displays an image
    bool hasImage;
public:
    Garbage(bool hasImage);
    bool overridable()
    {
        return false; // Cannot be placed over 
    }
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id()
    {
        return -1;
    }

    void toFile(FILE *file);
    void fromFile(FILE *file){};
};

/**
 * @brief An abstract class to represent all sprites that produce something when next to a garbage object
 * @author Isaac Hershhorn
 */
class Source : public Sprite
{
private:
    // Variables for controlling what is produced and when 
    int id_, cycles = 0, requiredCycles;
    // Whether the object is next to a garbage object
    bool hasSource = false;

public:
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);
    void recieve(int id);
    void init(int id, int requiredCycles, std::string name);

    void toFile(FILE *file);
    void fromFile(FILE *file);
};

class PlasticSource : public Source
{
public:
    PlasticSource();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id()
    {
        return 4;
    }
};

class MetalSource : public Source
{
public:
    MetalSource();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id()
    {
        return 5;
    }
};

class GlassSource : public Source
{
public:
    GlassSource();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated. 
     */
    int id()
    {
        return 6;
    }
};