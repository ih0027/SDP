#pragma once
#include <Sprite.h>

/* A struct to represent data associated with one side of a producer */
struct sideData
{
    int id;
    bool status;
};

/**
 * @brief A base abstract class to represent all sprites that take items and output different items
 * @author Isaac Hershhorn
 * Written to make creating producers easy
 */
class Producer : public Sprite
{
private:
    /* Defines what each side of the producer does. 0 is Nothing, positive is produced, negative is accepted. */
    sideData sides[4];
    /* Values for tracking when to finish producing an item */
    int frames = 0, requiredFrames;

public:
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);
    bool canRecieve(int direction, int item);
    void recieve(int id);
    void init(int sides[4], int requiredFrames, std::string name);

    void toFile(FILE *file);
    void fromFile(FILE *file);
};

class PlasticSmelter : public Producer
{
public:
    PlasticSmelter();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 10;
    }
};

class MetalSmelter : public Producer
{
public:
    MetalSmelter();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 11;
    }
};

class GlassSmelter : public Producer
{
public:
    GlassSmelter();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 12;
    }
};

class MetalGlassProducer : public Producer
{
public:
    MetalGlassProducer();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 20;
    }
};

class MetalPlasticProducer : public Producer
{
public:
    MetalPlasticProducer();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 21;
    }
};

class GlassPlasticProducer : public Producer
{
public:
    GlassPlasticProducer();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 22;
    }
};

/* Level 3 producer */

class FinalProducer : public Producer
{
public:
    FinalProducer();
    /**
     * @brief Returns the id of the sprite
     * @returns The id of the sprite
     * @author Isaac Hershhorn
     * Written to allow sprites to be diferentiated.
     */
    int id()
    {
        return 30;
    }
};