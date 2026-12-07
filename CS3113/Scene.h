#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"
#include <initializer_list>

constexpr int WINDOW_W = 768, WORLD_H = 432, WINDOW_H = 570;
constexpr int TILE = 8;

struct Trip
{
    SceneID arrivedFrom = NO_SCENE;
    bool introRead = false, hasLid = false, returnedLid = false;
    bool hasFuse = false, powered = false, toldJune = false;
    bool rescued = false, home = false;
    int knocks = 0;
    bool basementSearched = false;
    bool noticedJuneMissing = false;
    bool enteredSecondCar = false;
    bool enteredThirdCar = false;
    bool foundReport = false;
    bool chaseFinished = false;
    bool endingChosen = false;
};

struct GameState
{
    Entity *player = nullptr;
    Map *map = nullptr;
    SceneID nextSceneID = NO_SCENE;
};

struct Audio
{
    Music train{};
    Music score{};
    Sound lid{}, relay{}, pipe{}, chime{};
};
extern Audio gAudio;
void playCue(Sound sound);

class Scene
{
protected:
    explicit Scene(Trip &trip) : mTrip(trip) {}
    Trip &mTrip;
    GameState mGameState;
    std::vector<unsigned int> mTiles;
    std::vector<std::string> mLines;
    std::size_t mPage = 0;
    std::string mOptions;
    bool mFullScreen = false;
    int mKnocksRemaining = 0;
    float mKnockDelay = 0;

    void buildRoom(const char *art, int columns, int rows, int sheetColumns,
                   int sheetRows, Vector2 spawn);
    void backgroundTiles(int columns, int rows);
    Entity *stationary(const char *art, Vector2 position);
    Entity *makeChaseInspector(Vector2 position);
    bool near(Vector2 point, float radius = 15) const;
    void say(std::initializer_list<std::string> lines);
    void playDialogueCue();
    void ask(const char *line, const char *options);
    void knock(int count);
    virtual void interact() = 0;
    virtual void choose(int) {}
    virtual void finishedText() {}
    virtual const char *hint() const = 0;

public:
    virtual ~Scene() = default;
    virtual void initialise() = 0;
    virtual void processInput();
    virtual void update(float seconds);
    virtual void render() = 0;
    virtual void shutdown();
    void renderText() const;
    void stayAtCheckpoint();
    bool fullScreenText() const { return mFullScreen; }
    const GameState &getState() const { return mGameState; }
};
#endif