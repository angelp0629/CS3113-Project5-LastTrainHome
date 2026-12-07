#include "LevelB.h"

namespace {
const Vector2 TRAIN = {132,69}, PHONE = {195,70}, GATE = {193,128};
}

void LevelB::initialise()
{
    backgroundTiles(29,18);
    Vector2 spawn = mTrip.arrivedFrom == LEVEL_C ? Vector2{192,118} : Vector2{132,80};
    buildRoom("assets/game/platform.png",29,18,29,18,spawn);
    Map *map = mGameState.map;
    map->openFloor(9,9,17,2);  // platform edge
    map->openFloor(9,11,3,5);  // left of benches
    map->openFloor(22,11,4,5); // right of benches
    map->openFloor(10,14,16,3);
}

const char *LevelB::hint() const
{
    if (near(TRAIN))
        return "E: Return to the train";

    if (near(PHONE))
        return "E: Inspect the station phone";

    if (near(GATE))
        return "E: Inspect the service gate";

    return "Bell Street / Station platform";
}

void LevelB::interact()
{
    // Return to the train and June.
    if (near(TRAIN))
    {
        mGameState.nextSceneID = LEVEL_A;
        return;
    }

    // Inspect the gate leading downstairs.
    if (near(GATE))
    {
        if (mTrip.toldJune)
        {
            mGameState.nextSceneID = LEVEL_C;
        }
        else if (mTrip.knocks)
        {
            say({
                "[The gate is unlocked.]",
                "NICO: Someone answered the phone. I should tell June first."
            });
        }
        else
        {
            say({
                "[A locked gate blocks the stairs downstairs.]",
                "NICO: June said Cal was working beneath the station.",
                "NICO: Maybe the phone can help me find a way down."
            });
        }

        return;
    }

    // Only use the phone when Nico is close enough.
    if (!near(PHONE))
    {
        say({
            "NICO: I should check the station phone or look around the platform."
        });

        return;
    }

    // The phone needs a fuse before it can be used.
    if (!mTrip.powered)
    {
        if (!mTrip.hasFuse)
        {
            say({
                "NICO: This must be the phone June was talking about.",
                "[Nico picks up the receiver, but there is no sound.]",
                "[The fuse socket inside the phone cabinet is empty.]",
                "[A note is taped beside the socket.]",
                "CAL: Spare fuse is in the red service bag on the train.",
                "NICO: I should look around the seats on the train."
            });
        }
        else
        {
            mTrip.powered = true;
            playCue(gAudio.relay);

            say({
                "NICO: The fuse from the service bag should fit here.",
                "[Nico places the fuse into the empty socket.]",
                "[The phone's green light turns on.]",
                "NICO: There are two buttons: Playback and Maintenance.",
                "NICO: I should pick up the receiver and try them."
            });
        }

        return;
    }

    // Once the phone has power, let the player choose a line.
    mMenu = LINE_SELECT;

    ask(
        "[Nico picks up the receiver.]",
        "1   Playback       2   Maintenance line"
    );
}

void LevelB::choose(int option)
{
    if (mMenu == LINE_SELECT)
    {
        // The playback button plays an old recording.
        if (option == 1)
        {
            playCue(gAudio.relay);

            say({
                "[A recording begins to play.]",
                "[A man coughs. Static crackles through the receiver.]",
                "RECORDING: I'm clear.",
                "[The recording stops.]",
                "NICO: Is that the radio message June heard?"
            });
        }

        // If the player has already spoken to the voice, it answers again.
        else if (mTrip.knocks)
        {
            knock(mTrip.knocks);

            say({
                "VOICE: I'm still down here.",
                "VOICE: Please tell June I need help."
            });
        }

        // The first time the player chooses the maintenance line.
        else
        {
            mMenu = KNOCK_TEST;

            ask(
                "VOICE: Hello? Who's up there?",
                "1   Ask for one knock       2   Ask for two knocks"
            );
        }

        return;
    }

    // Save the player's choice so it can matter later in the game.
    mTrip.knocks = option;
    knock(option);

    say({
        option == 1
            ? "[A single knock comes from beneath the platform.]"
            : "[Two knocks come from beneath the platform.]",

        "NICO: Someone's down there. Can you hear me?",
        "VOICE: Yes. My name is Cal. I'm stuck downstairs.",
        "NICO: June is here. She told me you disappeared years ago.",
        "CAL: Years? I've only been down here a few minutes.",
        "NICO: June said there was a blackout. Do you remember it?",
        "CAL: The lights went out while I was working.",
        "CAL: I tried to call June, but the radio stopped working.",
        "NICO: How do I get down to you?",
        "CAL: There's a service gate on the platform. I can unlock it.",
        "[A small click comes from the gate across the platform.]",
        "NICO: I should tell June someone answered the phone."
    });
}

void LevelB::render()
{
    mGameState.map->render();
    DrawRectangle(189,63,12,10,{7,24,33,255});
    DrawRectangle(191,65,7,2,{184,205,171,255});
    DrawRectangle(191,69,2,2,mTrip.powered ? LIME : GRAY);
    for (int x=185; x<=201; x+=4) DrawRectangle(x,126,2,7,{48,104,80,255});
    if (mTrip.knocks) DrawRectangle(185,125,3,2,LIME);
    mGameState.player->render();
}