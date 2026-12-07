#include "LevelE.h"

namespace
{
    // The door back to the second car.
    const Vector2 SECOND_CAR = {308, 80};

    // The inspector's report on a seat.
    const Vector2 REPORT = {153, 68};

    // The far end of this car.
    const Vector2 FAR_DOOR = {28, 80};
}

void LevelE::initialise()
{
    backgroundTiles(42, 18);

    // Nico enters from the right side of the car.
    Vector2 spawn = {290, 84};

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
        mInspector = makeChaseInspector({45, 84});
    }

    if (!mTrip.enteredThirdCar)
    {
        mTrip.enteredThirdCar = true;

        say({
            "[Nico steps into the next car.]",

            "[The door shuts behind him.]",

            "NICO: June? I heard someone in here.",

            "[The seats are empty.]",

            "[A paper is tucked into the seat across the aisle.]",

            "NICO: What is this?"
        });
    }
}

const char *LevelE::hint() const
{
    if (near(SECOND_CAR))
        return "E: Return to the second car";

    if (near(FAR_DOOR))
        return "E: Inspect the door";

    if (near(REPORT) && !mTrip.foundReport)
        return "E: Read the report";

    if (near(REPORT) && mTrip.foundReport)
        return "The report is in your pocket";

        return mTrip.foundReport
        ? "Run right / Return to the second car"
        : "Third car / Search for June";
}

void LevelE::interact()
{
    if (near(SECOND_CAR))
    {
        mGameState.nextSceneID = LEVEL_D;
        return;
    }

    if (near(FAR_DOOR))
    {
        say({
            "[The door at the end of the car is locked.]",

            "NICO: June can't have gone this way."
        });

        return;
    }

    if (near(REPORT))
    {
        if (!mTrip.foundReport)
        {
            mTrip.foundReport = true;
            mInspector = makeChaseInspector({45, 84});

            say({
                "[Nico unfolds an old inspection report.]",

                "REPORT: Bell Street safety inspection.",

                "REPORT: The maintenance door's safety release\n"
                "had been deliberately disabled.",

                "REPORT: Cal found evidence of the damage\n"
                "before the blackout.",

                "REPORT: June had access to the maintenance area.",

                "[A later note is attached to the report.]",

                "NOTE: The inspector went downstairs to find Cal\n"
                "after the blackout.",

                "NOTE: He was wearing a dark inspection coat.\n"
                "Neither man returned.",

                "NICO: The report from June's note...",

                "NICO: She knew Cal found something.",

                "[Nico puts the report in his pocket.]",

                "[A heavy footstep sounds behind him.]",

                "[The figure from the tunnels stands at the end\n"
                "of the car, wearing a dark coat.]",

                "NICO: Is that the inspector?",

                "NICO: I need to get back to the first car!"
            });
        }
        else
        {
            say({
                "[The report is folded in Nico's pocket.]",

                "NICO: I should get back to the first car."
            });
        }
    }
}

void LevelE::update(float seconds)
{
    Scene::update(seconds);

    // Don't move the inspector while dialogue is on screen.
    if (!mInspector || !mLines.empty())
        return;

    // Move toward the right end of the car.
    mInspector->updateFollower(seconds, mGameState.map, mGameState.player);

    // If the inspector catches Nico, restart this car's chase.
    if (near(mInspector->getPosition(), 7.5f))
    {
        mGameState.player->setPosition({153, 84});
        mInspector->setPosition({45, 84});
        mInspector->setDirection(RIGHT);


        say({
            "[The figure reaches Nico. The lights flicker.]",

            "[Nico finds himself back beside the seat.]",

            "NICO: I need to get to the door!"
        });
    }
}

void LevelE::render()
{
    mGameState.map->render();

    // Draw the report until Nico picks it up.
    if (!mTrip.foundReport)
    {
        DrawRectangle(
            int(REPORT.x) - 4,
            int(REPORT.y) - 3,
            8,
            6,
            {224, 248, 207, 255}
        );

        DrawRectangle(
            int(REPORT.x) - 2,
            int(REPORT.y) - 1,
            4,
            1,
            {48, 104, 80, 255}
        );
    }
    if (mInspector)
        mInspector->render();
    mGameState.player->render();
}

void LevelE::shutdown()
{
    delete mInspector;
    mInspector = nullptr;

    Scene::shutdown();
}