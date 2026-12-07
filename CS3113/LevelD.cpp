#include "LevelD.h"

namespace
{
    // The door back to the first car.
    const Vector2 FIRST_CAR = {308, 80};

    // The door leading farther down the train.
    const Vector2 NEXT_CAR = {28, 80};

    // A note left on one of the seats.
    const Vector2 NOTE = {153, 68};
}

void LevelD::initialise()
{
    backgroundTiles(42, 18);

    // Nico enters this car from the right.
    Vector2 spawn;

    if (mTrip.arrivedFrom == LEVEL_E)
    {
        // Nico is returning from the third car.
        spawn = {45, 84};
    }
    else
    {
        // Nico is entering from the first car.
        spawn = {290, 84};
    }
    buildRoom(
        "assets/game/carriage.png",
        42, 18,
        42, 18,
        spawn
    );

    Map *map = mGameState.map;

    map->openFloor(2, 9, 38, 3);
    map->openFloor(2, 8, 7, 6);
    map->openFloor(33, 9, 7, 5);

    if (mTrip.foundReport && !mTrip.chaseFinished)
    {
        mInspector = makeChaseInspector({20, 84});

        say({
            "[The door swings open behind Nico.]",

            "[The figure follows him into the second car.]",

            "NICO: Keep moving. The first car is just ahead!"
        });
    }

    if (!mTrip.enteredSecondCar)
    {
        mTrip.enteredSecondCar = true;

        say({
            "[The door closes softly behind Nico.]",

            "NICO: June? Are you in here?",

            "[There is no answer.]",

            "[A piece of paper rests on one of the seats.]",

            "NICO: Maybe someone left it behind."
        });
    }
}

const char *LevelD::hint() const
{
    if (near(FIRST_CAR))
        return "E: Return to the first car";

    if (near(NEXT_CAR))
        return "E: Inspect the next car";

    if (near(NOTE))
        return "E: Read the note";

    if (mTrip.foundReport && !mTrip.chaseFinished)
        return "Run right / Return to the first car";

    return "Second car / Look for June";
}

void LevelD::interact()
{
    if (near(FIRST_CAR))
    {
        mGameState.nextSceneID = LEVEL_A;
        return;
    }

    if (near(NEXT_CAR))
    {
        mGameState.nextSceneID = LEVEL_E;
        return;
    }

    if (near(NOTE))
    {
        say({
            "[A folded note lies on the seat.]",

            "NOTE: Cal, I know you found the report.",

            "NOTE: Meet me downstairs before you show anyone.",

            "NOTE: Please come alone. - June",

            "NICO: What report was June talking about?",

            "NICO: She said Cal was working downstairs.",

            "NICO: She didn't say she asked him to meet her."
        });
    }
}

void LevelD::update(float seconds)
{
    Scene::update(seconds);

    // Pause the chase while dialogue is being displayed.
    if (!mInspector || !mLines.empty())
        return;

    mInspector->updateFollower(seconds, mGameState.map, mGameState.player);

    if (near(mInspector->getPosition(), 7.5f))
    {
        mGameState.player->setPosition({55, 84});
        mInspector->setPosition({20, 84});
        mInspector->setDirection(RIGHT);


        say({
            "[The figure reaches Nico. The lights flicker.]",

            "[Nico is back at the entrance to the car.]",

            "NICO: I have to keep moving!"
        });
    }
}

void LevelD::render()
{
    mGameState.map->render();

    // A small piece of paper on the seat.
    DrawRectangle(
        int(NOTE.x) - 4,
        int(NOTE.y) - 3,
        8,
        6,
        {224, 248, 207, 255}
    );

    DrawRectangle(
        int(NOTE.x) - 2,
        int(NOTE.y) - 1,
        4,
        1,
        {48, 104, 80, 255}
    );
    if (mInspector)
        mInspector->render();
    mGameState.player->render();
}

void LevelD::shutdown()
{
    delete mInspector;
    mInspector = nullptr;

    Scene::shutdown();
}