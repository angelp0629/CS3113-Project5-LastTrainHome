#ifndef LEVEL_E_H
#define LEVEL_E_H

#include "Scene.h"

class LevelE : public Scene
{
    // The shadow following Nico in this car.
    Entity *mInspector = nullptr;

    void interact() override;
    const char *hint() const override;

public:
    explicit LevelE(Trip &trip) : Scene(trip) {}

    void initialise() override;
    void update(float seconds) override;
    void render() override;
    void shutdown() override;
};

#endif