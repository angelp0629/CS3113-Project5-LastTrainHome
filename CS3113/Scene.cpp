#include "Scene.h"

Audio gAudio;
void playCue(Sound sound)
{
    if (sound.frameCount) PlaySound(sound);
}

void Scene::backgroundTiles(int columns, int rows)
{
    mTiles.resize(columns * rows);
    for (std::size_t i = 0; i < mTiles.size(); ++i) mTiles[i] = i + 1;
}

void Scene::buildRoom(const char *art, int columns, int rows, int sheetColumns,
                      int sheetRows, Vector2 spawn)
{
    Vector2 centre = {columns * TILE / 2.0f, rows * TILE / 2.0f};
    mGameState.map = new Map(columns, rows, mTiles.data(), art, TILE,
                             sheetColumns, sheetRows, centre);
    // Top row of the source sheet. The side view is mirrored for left.
    const std::map<Direction, std::vector<int>> walk = {
        {DOWN, {0,3,4,5}}, {UP, {1,6,7,8}},
        {RIGHT,{2,9,10,11}}, {LEFT,{2,9,10,11}}
    };
    mGameState.player = new Entity(spawn, {16,16}, "assets/game/nico.png",
                                   ATLAS, {3,12}, walk, PLAYER);
    mGameState.player->setDirection(DOWN);
    mGameState.player->mirrorLeftFromRight();
    mGameState.player->setColliderDimensions({7,6});
    mGameState.player->setSpeed(52);
    mGameState.player->setFrameSpeed(8);
}

Entity *Scene::stationary(const char *art, Vector2 position)
{
    const std::map<Direction, std::vector<int>> poses = {
        {DOWN,{0}}, {UP,{1}}, {LEFT,{2}}, {RIGHT,{2}}
    };
    Entity *person = new Entity(position, {16,16}, art, ATLAS, {1,3}, poses, NPC);
    person->setDirection(DOWN);
    person->mirrorLeftFromRight();
    return person;
}

Entity *Scene::makeChaseInspector(Vector2 position)
{
    const std::map<Direction, std::vector<int>> walk = {
        {DOWN,  {0, 3, 4, 5}},
        {UP,    {1, 6, 7, 8}},
        {RIGHT, {2, 9, 10, 11}},
        {LEFT,  {2, 9, 10, 11}}
    };

    Entity *inspector = new Entity(
        position, {16, 16}, "assets/game/nico.png",
        ATLAS, {3, 12}, walk, NPC
    );

    inspector->setAIType(FOLLOWER);
    inspector->setDirection(RIGHT);
    inspector->mirrorLeftFromRight();
    inspector->setColliderDimensions({7, 6});
    inspector->setSpeed(45);
    inspector->setFrameSpeed(8);
    inspector->setTint({49, 66, 75, 255});
    return inspector;
}

bool Scene::near(Vector2 point, float radius) const
{
    return Vector2Distance(mGameState.player->getPosition(), point) <= radius;
}

void Scene::playDialogueCue()
{
    // There is no page to check if the dialogue is empty.
    if (mLines.empty() || mPage >= mLines.size())
        return;

    const std::string &line = mLines[mPage];

    // Bad ending: something metallic falls and rolls.
    if (line.find("something metallic falls") != std::string::npos)
    {
        playCue(gAudio.lid);
    }

    // Basement gate: a small click is heard.
    if (line.find("small click") != std::string::npos)
    {
        playCue(gAudio.relay);
    }
}

void Scene::say(std::initializer_list<std::string> lines)
{
    mLines = lines;
    mPage = 0;
    mOptions.clear();

    // Play a cue if the first page needs one.
    playDialogueCue();
}

void Scene::ask(const char *line, const char *options)
{
    say({line});
    mOptions = options;
}

void Scene::knock(int count)
{
    playCue(gAudio.pipe);
    mKnocksRemaining = count - 1;
    mKnockDelay = 0.42f;
}

void Scene::processInput()
{
    Entity *player = mGameState.player;
    player->resetMovement();
    if (!mOptions.empty())
    {
        int option = 0;
        if (IsKeyPressed(KEY_ONE)) option = 1;
        if (IsKeyPressed(KEY_TWO)) option = 2;
        if (option) { say({}); choose(option); }
        return;
    }
    if (!mLines.empty())
    {
        if (IsKeyPressed(KEY_ENTER) && mKnocksRemaining == 0)
        {
            ++mPage;

            if (mPage == mLines.size())
            {
                say({});
                finishedText();
            }
            else
            {
                // A new dialogue page is now visible.
                playDialogueCue();
            }
        }
        return;
    }
    if (IsKeyPressed(KEY_E)) { interact(); return; }
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) player->moveLeft();
    else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player->moveRight();
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player->moveUp();
    else if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player->moveDown();
    if (GetLength(player->getMovement()) > 1.0f) player->normaliseMovement();
}

void Scene::update(float seconds)
{
    mGameState.player->updateTopDown(seconds, mGameState.map);
    if (mKnocksRemaining > 0)
    {
        mKnockDelay -= seconds;
        if (mKnockDelay <= 0)
        {
            playCue(gAudio.pipe);
            --mKnocksRemaining;
            mKnockDelay = 0.42f;
        }
    }
}

void Scene::renderText() const
{
    int y = WORLD_H + 14;
    if (mFullScreen) { ClearBackground(BLACK); y = WINDOW_H / 2 - 52; }
    else DrawRectangle(0, WORLD_H, WINDOW_W, WINDOW_H-WORLD_H, {12,23,29,255});
    const char *line = mLines.empty() ? hint() : mLines[mPage].c_str();
    DrawText(line, 24, y, 20, {224,248,207,255});
    const char *keys = "WASD / arrows   Walk       E   Inspect";
    if (!mLines.empty()) keys = "Enter   Continue";
    if (!mOptions.empty()) keys = mOptions.c_str();
    DrawText(keys, 24, y + 83, 16, {157,199,161,255});
}

void Scene::stayAtCheckpoint()
{
    mGameState.nextSceneID = NO_SCENE;
}

void Scene::shutdown()
{
    delete mGameState.player;
    delete mGameState.map;
    mGameState = GameState{};
    mTiles.clear();
    say({});
    mFullScreen = false;
    mKnocksRemaining = 0;
}