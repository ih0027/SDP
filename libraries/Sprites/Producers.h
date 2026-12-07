#pragma once
#include <Sprite.h>

struct sideData{
    int id;
    bool status;
};

class Producer : public Sprite
{
private:
    /* Defines what each side of the producer does. 0 is Nothing, positive is produced, negative is accepted. */
    sideData sides[4];
    int frames = 0, requiredFrames;

public:
    void update(Sprite *above, Sprite *below, Sprite *left, Sprite *right);
    bool canRecieve(int direction, int item);
    void recieve(int id);
    void init(int sides[4], int requiredFrames, std::string name);

    void toFile(FILE* file);
    void fromFile(FILE* file);
};

class PlasticSmelter : public Producer{
    public:
        PlasticSmelter();
        int id(){
            return 10;
        }
};

class MetalSmelter : public Producer{
    public:
        MetalSmelter();
        int id(){
            return 11;
        }
};

class GlassSmelter : public Producer{
    public:
        GlassSmelter();
        int id(){
            return 12;
        }
};

class MetalGlassProducer : public Producer{
    public:
        MetalGlassProducer();
        int id(){
            return 20;
        }
};

class MetalPlasticProducer : public Producer{
    public:
        MetalPlasticProducer();
        int id(){
            return 21;
        }
};

class GlassPlasticProducer : public Producer{
    public:
        GlassPlasticProducer();
        int id(){
            return 22;
        }
};

/* Level 3 producer */

class FinalProducer : public Producer{
    public:
        FinalProducer();
        int id(){
            return 30;
        }
};