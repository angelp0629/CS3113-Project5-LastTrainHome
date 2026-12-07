#ifndef MENU_SCENE_H
#define MENU_SCENE_H

#include "Scene.h"

class MenuScene : public Scene
{
    void interact() override {}
    const char *hint() const override { return ""; }

public:
    explicit MenuScene(Trip &trip) : Scene(trip) {}

    void initialise() override;
    void processInput() override;
    void update(float) override {}
    void render() override;
};

#endif