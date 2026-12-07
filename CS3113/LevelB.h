#ifndef LEVEL_B_H
#define LEVEL_B_H
#include "Scene.h"

class LevelB : public Scene
{
    enum PhoneMenu { LINE_SELECT, KNOCK_TEST };
    PhoneMenu mMenu = LINE_SELECT;
    void interact() override;
    void choose(int option) override;
    const char *hint() const override;
public:
    explicit LevelB(Trip &trip) : Scene(trip) {}
    void initialise() override;
    void render() override;
};
#endif