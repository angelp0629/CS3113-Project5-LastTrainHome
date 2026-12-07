#ifndef LEVEL_A_H
#define LEVEL_A_H
#include "Scene.h"

class LevelA : public Scene
{
    Entity *mJune = nullptr;
    Entity *mCal = nullptr;
    float mLidRoll = 0, mBoarding = 0;
    bool mJuneReturning = false;
    void interact() override;
    void choose(int option) override;
    void finishedText() override;
    const char *hint() const override;
public:
    explicit LevelA(Trip &trip) : Scene(trip) {}
    void initialise() override;
    void update(float seconds) override;
    void render() override;
    void shutdown() override;
};
#endif