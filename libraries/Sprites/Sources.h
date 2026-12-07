#pragma once

#include <Sprite.h>

class Garbage : public Sprite
{
private:
    bool hasImage;
public:
    Garbage(bool hasImage);
    bool overridable()
    {
        return false;
    }
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);
    int id()
    {
        return -1;
    }

    void toFile(FILE *file);
    void fromFile(FILE *file){};
};

/**
 * @brief A base class for all sprites that produce items
 */
class Source : public Sprite
{
private:
    int id_, cycles = 0, requiredCycles;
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
    int id()
    {
        return 4;
    }
};

class MetalSource : public Source
{
public:
    MetalSource();
    int id()
    {
        return 5;
    }
};

class GlassSource : public Source
{
public:
    GlassSource();
    int id()
    {
        return 6;
    }
};