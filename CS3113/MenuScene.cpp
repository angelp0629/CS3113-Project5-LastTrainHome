#include "MenuScene.h"

void MenuScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
}

void MenuScene::processInput()
{
    if (IsKeyPressed(KEY_ENTER))
        mGameState.nextSceneID = LEVEL_A;
}

void MenuScene::render()
{
    const Color bright = {224, 248, 207, 255};
    const Color dim    = {157, 199, 161, 255};

    DrawText("12:41 AM  /  LAST LOCAL", 64, 54, 20, dim);
    DrawText("LAST TRAIN HOME", 64, 100, 48, bright);
    DrawText("The last stop isn't always home.", 66, 162, 20, dim);

    DrawText("CONTROLS",               66, 244, 20, bright);
    DrawText("WASD or arrows: Move",   66, 280, 20, dim);
    DrawText("E: Inspect or talk",     66, 310, 20, dim);
    DrawText("Enter: Continue text",   66, 340, 20, dim);
    DrawText("1 or 2: Choose a reply", 66, 370, 20, dim);
    DrawText("R: Restart   Esc: Quit", 66, 400, 20, dim);

    DrawText("Press ENTER to start", 66, 484, 24, bright);
}