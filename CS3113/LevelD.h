#ifndef LEVEL_D_H
#define LEVEL_D_H

#include "Scene.h"

class LevelD : public Scene
{
    Entity *mInspector = nullptr;

    void interact() override;
    const char *hint() const override;

public:
    explicit LevelD(Trip &trip) : Scene(trip) {}

    void initialise() override;
    void update(float seconds) override;
    void render() override;
    void shutdown() override;
};

#endif