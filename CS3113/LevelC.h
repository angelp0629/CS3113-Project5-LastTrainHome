#ifndef LEVEL_C_H
#define LEVEL_C_H
#include "Scene.h"

class LevelC : public Scene
{
    Entity *mInspector = nullptr;
    bool mHeardReply = false;
    void interact() override;
    const char *hint() const override;
public:
    explicit LevelC(Trip &trip) : Scene(trip) {}
    void initialise() override;
    void update(float seconds) override;
    void render() override;
    void shutdown() override;
};
#endif