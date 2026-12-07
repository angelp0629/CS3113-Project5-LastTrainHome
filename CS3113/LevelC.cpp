#include "LevelC.h"

namespace
{
    // Stairs back to the platform.
    const Vector2 STAIRS = {36, 148};

    // Top-left hall: signal room and recording.
    const Vector2 WRONG = {36, 32};

    // Bottom-left hall: maintenance room and knocks.
    const Vector2 PUMP = {228, 180};

    const char *const PLAN[] = {
        "############################################",
        "############################################",
        "######################.............#########",
        "###....###############.............#########",
        "###....######....#####.............#########",
        "###....######....#####....##################",
        "###....######....#####....###########....###",
        "###....######....#####....###########....###",
        "###.............................#####....###",
        "###......................................###",
        "###......................................###",
        "###......................................###",
        "###....##....########....####............###",
        "##.....##....########....####....###########",
        "##.....##....########....####....###########",
        "##.....##....########....####....###########",
        "##.....##....########....####....###########",
        "##.....##....########....####....###########",
        "##.....##................####....###########",
        "##.....##................####....###########",
        "##.....##................####....###########",
        "#########################........###########",
        "#########################........###########",
        "############################################"
    };
}

void LevelC::initialise()
{
    const int columns = 44, rows = sizeof(PLAN) / sizeof(PLAN[0]);
    // Two 8-pixel tiles from platform.png. The floor plan is original.
    const unsigned int wall = 1, floor = 1 + 9*29 + 12;
    mTiles.clear();
    for (int y=0; y<rows; ++y)
        for (int x=0; x<columns; ++x)
            mTiles.push_back(PLAN[y][x] == '.' ? floor : wall);
    buildRoom("assets/game/platform.png",columns,rows,29,18,STAIRS);
    for (int y=0; y<rows; ++y)
        for (int x=0; x<columns; ++x)
            if (PLAN[y][x] == '.') mGameState.map->openFloor(x,y,1,1);
    mHeardReply = false;

    const std::map<Direction, std::vector<int>> inspectorWalk = {
        {DOWN,  {0, 3, 4, 5}},
        {UP,    {1, 6, 7, 8}},
        {RIGHT, {2, 9, 10, 11}},
        {LEFT,  {2, 9, 10, 11}}
    };

    mInspector = new Entity(
        {110, 84}, {16, 16},
        "assets/game/nico.png",
        ATLAS, {3, 12}, inspectorWalk, NPC
    );

    mInspector->setAIType(PATROLLER);
    mInspector->setDirection(RIGHT);
    mInspector->mirrorLeftFromRight();
    mInspector->setColliderDimensions({7, 6});
    mInspector->setSpeed(27);
    mInspector->setFrameSpeed(8);
    mInspector->setTint({49, 66, 75, 255});
    if (!mTrip.basementSearched)
    {
        say({
            "[Footsteps echo through the maintenance tunnels.]",
            "NICO: Cal said he was stuck down here.",
            "NICO: I should look around and find where he's calling from."
        });
    }
    else
    {
        say({
            "NICO: I already checked the room.",
            "NICO: I need to get back to June."
        });
    }
}

const char *LevelC::hint() const
{
    if (near(STAIRS))
        return "E: Return to the platform";

    if (near(WRONG))
        return "E: Inspect the signal room";

    if (near(PUMP))
        return "E: Inspect the maintenance room";

    return "Maintenance tunnels / Search for Cal";
}

void LevelC::interact()
{
    // Return to the station platform.
    if (near(STAIRS))
    {
        mGameState.nextSceneID = LEVEL_B;
        return;
    }

    // The signal room contains an old recording from the blackout.
    if (near(WRONG))
    {
        say({
            "[An old speaker sits inside the signal room.]",
            "[Static crackles through the speaker.]",

            "CAL: I'm clear.",

            "NICO: That's the same recording I heard on the phone.",

            "[The recording continues through the static.]",

            "CAL: June? Why did you lock the door?",

            "JUNE: I need you to stay and listen to me.",

            "[There is a metallic crash. The recording cuts out.]",

            "NICO: June never mentioned being down here with Cal."
        });

        return;
    }

    // The first time Nico checks the maintenance room,
    // he hears the same number of knocks from the phone call.
    if (near(PUMP) && !mHeardReply && !mTrip.basementSearched)
    {
        knock(mTrip.knocks);
        mHeardReply = true;

        say({
            mTrip.knocks == 1
                ? "[A single knock comes from behind the door.]"
                : "[Two knocks come from behind the door.]",

            "NICO: Cal? I'm here. Can you hear me?",
            "VOICE: The door is locked. There's a bolt on your side.",
            "NICO: Hold on. I'll open it."
        });

        return;
    }

    // The second interaction opens the room.
    // The second interaction opens the room.
    if (near(PUMP) && mHeardReply && !mTrip.basementSearched)
    {
        mTrip.basementSearched = true;

        say({
            "[Nico slides the bolt back and opens the door.]",

            "[The maintenance room is empty.]",

            "NICO: Cal? Where did you go?",

            "[A folded inspection report lies on the floor.]",

            "REPORT: June said Cal had already gone home.",

            "REPORT: His coat and tools were still downstairs.",

            "NICO: Why would June say he had gone home?",

            "[A speaker above the door crackles to life.]",

            "VOICE: You took too long.",

            "NICO: Cal? What are you talking about?",

            "VOICE: She came looking for me.",

            "NICO: Who did?",

            "VOICE: June.",

            "NICO: I need to find June and ask her about this."
        });

        return;
    }

    // A reminder if the player checks the room again.
    if (near(PUMP) && mTrip.basementSearched)
    {
        say({
            "[The maintenance room is still empty.]",
            "NICO: I need to find June."
        });
    }
}

void LevelC::update(float seconds)
{
    Scene::update(seconds);

    // Pause the patrol while the player reads dialogue.
    if (!mLines.empty()) return;

    mInspector->updatePatrol(seconds, mGameState.map, 105.0f, 220.0f);

    if (near(mInspector->getPosition(), 7.5f))
    {
        mGameState.player->setPosition(STAIRS);
        say({
            "[The figure brushes past Nico.]",
            "[The lights flicker. The sound of footsteps stops.]",
            "[When Nico looks up, he is back at the stairwell.]",
            "NICO: How did I get back here?",
            mTrip.basementSearched
                ? "NICO: I need to get back upstairs and find June."
                : "NICO: I should avoid that figure and keep looking for Cal."
        });
    }
}

void LevelC::render()
{
    mGameState.map->render();
    // Signal-room door at the top of the maze.
    DrawRectangle(
        int(WRONG.x) - 5,
        int(WRONG.y) - 6,
        10,
        9,
        {48, 104, 80, 255}
    );

    DrawPixel(
        int(WRONG.x) + 2,
        int(WRONG.y),
        {224, 248, 207, 255}
    );

    // Maintenance-room door at the bottom of the passage.
    DrawRectangle(
        int(PUMP.x) - 5,
        int(PUMP.y) - 3,
        10,
        8,
        {48, 104, 80, 255}
    );

    DrawPixel(
        int(PUMP.x) + 2,
        int(PUMP.y),
        {224, 248, 207, 255}
    );
    DrawRectangle(32, 146, 8, 2, GRAY);
    DrawRectangle(32, 149, 8, 2, GRAY);
    mInspector->render();    
    mGameState.player->render();
}

void LevelC::shutdown()
{
    delete mInspector;
    mInspector = nullptr;
    Scene::shutdown();
}