/**
* Author: Angel Perez
* Assignment: Last Train Home
* Date due: December 14th, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/LevelD.h"
#include "CS3113/LevelE.h"
#include "CS3113/MenuScene.h"
#include "CS3113/Effects.h"
#include "CS3113/ShaderProgram.h"
#include <algorithm>

constexpr float STEP = 1.0f / 60.0f;
Trip gTrip;
AppStatus gAppStatus = RUNNING;
std::map<SceneID, Scene *> gLevels;
Scene *gCurrentScene = nullptr;
SceneID gRoom = NO_SCENE;
Camera2D gCamera{};
ShaderProgram gShader;
Effects gFade({WINDOW_W/2.0f, WORLD_H/2.0f}, WINDOW_W, WORLD_H);
float gAccumulator = 0;
float gPreviousTicks = 0.0f;

Sound optionalSound(const char *path)
{
    return IsAudioDeviceReady() && FileExists(path) ? LoadSound(path) : Sound{};
}

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gTrip.arrivedFrom = gRoom;
    gRoom = id;
    gCurrentScene = gLevels.at(id);
    gCurrentScene->initialise();
    gFade.start(FADEIN);
}

void initialise()
{
    InitWindow(WINDOW_W, WINDOW_H, "Last Train Home");
    InitAudioDevice();
    SetTargetFPS(60);
    const char *art[] = {"nico.png","june.png","cal.png","carriage.png","platform.png"};
    for (const char *name : art) {
        std::string path = std::string("assets/game/") + name;
        if (!FileExists(path.c_str())) {
            TraceLog(LOG_ERROR, "Missing artwork: %s", path.c_str());
            gAppStatus = TERMINATED;
        }
    }
    if (gAppStatus != RUNNING) return;
    gCamera.offset = {WINDOW_W/2.0f, WORLD_H/2.0f};
    gCamera.zoom = 3;
    gFade.setViewOffset(gCamera.offset);
    gFade.setEffectSpeed(1.6f);
    gShader.load("shaders/vertex.glsl","shaders/fragment.glsl");
    gAudio.lid = optionalSound("assets/game/lid.ogg");
    gAudio.relay = optionalSound("assets/game/relay.ogg");
    gAudio.pipe = optionalSound("assets/game/knock.ogg");
    gAudio.chime = optionalSound("assets/game/chime.ogg");
    if (IsAudioDeviceReady() && FileExists("assets/game/train.wav")) {
        gAudio.train = LoadMusicStream("assets/game/train.wav");
        if (gAudio.train.frameCount) {
            gAudio.train.looping = true;
            SetMusicVolume(gAudio.train, 0.8f);
            PlayMusicStream(gAudio.train);
        }
    }
    if (IsAudioDeviceReady() && FileExists("assets/game/score.ogg"))
    {
        gAudio.score = LoadMusicStream("assets/game/score.ogg");
        if (gAudio.score.frameCount)
        {
            gAudio.score.looping = true;
            SetMusicVolume(gAudio.score, 0.8f);
            PlayMusicStream(gAudio.score);
        }
    }
    gLevels[LEVEL_A] = new LevelA(gTrip);
    gLevels[LEVEL_B] = new LevelB(gTrip);
    gLevels[LEVEL_C] = new LevelC(gTrip);
    gLevels[LEVEL_D] = new LevelD(gTrip);
    gLevels[LEVEL_E] = new LevelE(gTrip);
    gLevels[MENU_SCENE] = new MenuScene(gTrip);
    switchToScene(MENU_SCENE);
    gPreviousTicks = static_cast<float>(GetTime());
}

void processInput()
{
    if (WindowShouldClose())
    {
        gAppStatus = TERMINATED;
        return;
    }

    if (gRoom != MENU_SCENE && IsKeyPressed(KEY_R))
    {
        gTrip = Trip{};
        gAccumulator = 0.0f;
        switchToScene(MENU_SCENE);
        return;
    }

    bool wasBlack = gCurrentScene->fullScreenText();

    // The active scene handles the keys:
    // MenuScene handles Enter; gameplay scenes handle movement and dialogue.
    gCurrentScene->processInput();

    if (wasBlack && !gCurrentScene->fullScreenText())
        gFade.start(FADEIN);
}

void update()
{
    if (gAudio.train.frameCount) UpdateMusicStream(gAudio.train);
    if (gAudio.score.frameCount) UpdateMusicStream(gAudio.score);
    float ticks = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    gAccumulator += deltaTime;
    while (gAccumulator >= STEP) {
        gCurrentScene->update(STEP);
        gFade.update(STEP, nullptr);
        gAccumulator -= STEP;
    }
    SceneID next = gCurrentScene->getState().nextSceneID;
    if (next != NO_SCENE) {
        if (gLevels.count(next)) switchToScene(next);
        else gCurrentScene->stayAtCheckpoint();
    }
    // The menu has no map or player for the camera to follow.
    if (gRoom == MENU_SCENE)
        return;
    const GameState &state = gCurrentScene->getState();

    float width = state.map->getMapColumns() * TILE;
    float height = state.map->getMapRows() * TILE;

    float halfViewWidth = WINDOW_W / (2.0f * gCamera.zoom);
    float halfViewHeight = WORLD_H / (2.0f * gCamera.zoom);

    Vector2 playerPosition = state.player->getPosition();

    // In the basement, keep Nico at the center of the play area.
    // This keeps him visible while exploring the larger maze.
    if (gRoom == LEVEL_C)
    {
        gCamera.target = playerPosition;
    }
    else
    {
        float cameraX = width / 2.0f;
        float cameraY = height / 2.0f;

        if (width > 2.0f * halfViewWidth)
        {
            cameraX = std::max(
                halfViewWidth,
                std::min(width - halfViewWidth, playerPosition.x)
            );
        }

        if (height > 2.0f * halfViewHeight)
        {
            cameraY = std::max(
                halfViewHeight,
                std::min(height - halfViewHeight, playerPosition.y)
            );
        }

        gCamera.target = {cameraX, cameraY};
    }
}

void render()
{
    BeginDrawing();
    ClearBackground(BLACK);
    if (gRoom == MENU_SCENE)
    {
        gCurrentScene->render();
        EndDrawing();
        return;
    }
    if (!gCurrentScene->fullScreenText()) {
        BeginMode2D(gCamera);
        gShader.begin();
        gShader.setVector2("lightPosition", gCurrentScene->getState().player->getPosition());
        float ambient = (gRoom == LEVEL_C) ? 0.05f : 0.68f;
        gShader.setFloat("ambient", ambient);
        float lightRadius = (gRoom == LEVEL_C) ? 35.0f : 90.0f;
        gShader.setFloat("lightRadius", lightRadius);
        gCurrentScene->render();
        gShader.end();

        // Tint the second and third train cars.
        // These dimensions cover the current scene's map.
        int mapWidth =
            gCurrentScene->getState().map->getMapColumns() * TILE;

        int mapHeight =
            gCurrentScene->getState().map->getMapRows() * TILE;

        if (gRoom == LEVEL_D)
        {
            // Second car: a subtle red tint.
            DrawRectangle(
                0, 0,
                mapWidth, mapHeight,
                {150, 0, 0, 70}
            );
        }
        else if (gRoom == LEVEL_E)
        {
            // Third car: darker, with a stronger red tint.
            DrawRectangle(
                0, 0,
                mapWidth, mapHeight,
                {0, 0, 0, 70}
            );

            DrawRectangle(
                0, 0,
                mapWidth, mapHeight,
                {170, 0, 0, 110}
            );
        }

        EndMode2D();
        gFade.render();
    }
    gCurrentScene->renderText();
    EndDrawing();
}

void shutdown()
{
    if (gCurrentScene) gCurrentScene->shutdown();
    for (const auto &entry : gLevels) delete entry.second;
    gLevels.clear();
    gShader.unload();
    if (gAudio.train.frameCount) UnloadMusicStream(gAudio.train);
    if (gAudio.score.frameCount) UnloadMusicStream(gAudio.score);
    for (Sound sound : {gAudio.lid, gAudio.relay, gAudio.pipe, gAudio.chime})
        if (sound.frameCount) UnloadSound(sound);
    if (IsAudioDeviceReady()) CloseAudioDevice();
    CloseWindow();
}

int main()
{
    initialise();
    while (gAppStatus == RUNNING) {
        processInput();
        if (gAppStatus == TERMINATED) break;
        update();
        render();
    }
    shutdown();
    return 0;
}