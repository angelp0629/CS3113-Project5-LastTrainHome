#include "LevelA.h"
#include <algorithm>

namespace {
const Vector2 LID = {118,86}, BAG = {235,69}, ROUTE = {153,68};
const Vector2 JUNE = {280,66}, DOOR = {308,72};
const float JUNE_SEARCH_SPOTS[] = {196.0f, 224.0f, 252.0f, 276.0f};

// June leaves her thermos near the door.
const Vector2 THERMOS = {270,82};

// Entrance to the next train car, at the left end of the aisle.
const Vector2 NEXT_CAR = {28,80};
}

void LevelA::initialise()
{
    mJuneReturning = false;
    backgroundTiles(42,18);
    Vector2 spawn;

    if (!mTrip.introRead)
    {
        // Beginning of the game.
        spawn = {83, 86};
    }
    else if (mTrip.arrivedFrom == LEVEL_D)
    {
        // Returning from the second car.
        spawn = {45, 84};
    }
    else
    {
        // Returning from the platform.
        spawn = {306, 84};
    }
    buildRoom("assets/game/carriage.png",42,18,42,18,spawn);
    Map *map = mGameState.map;
    map->openFloor(2,9,38,3); // aisle
    map->openFloor(2,8,7,6);  // standing space by left doors
    map->openFloor(33,9,7,5); // standing space by right doors
    // June is present at the beginning and returns after the chase.
    if (!mTrip.basementSearched || mTrip.chaseFinished)
    {
        mJune = stationary("assets/game/june.png", JUNE);
    }
    if (mJune && !mTrip.returnedLid)
    {
        mJune->setPosition({252, 84});
        mJune->setColliderDimensions({7, 6});
        mJune->setSpeed(18);
        mJune->setAIType(WANDERER);
        mJune->setAIState(IDLE);
    }
    mLidRoll = mTrip.introRead ? 1.0f : 0.0f;
    mBoarding = 0;
    if (mTrip.rescued) mCal = stationary("assets/game/cal.png", DOOR);
    if (!mTrip.introRead)
    {
        mFullScreen = true;
        say({"12:41 AM\nMom:   You on the train?\nNICO:   Yeah. Two stops. Leave the chain off.",
             "MOM:\nIt's off. Rice is in the blue pot.\nDon't put the whole pot in the microwave again.",
             "[The brakes catch. A metal lid rolls along the aisle.]\nPA:   Arriving at Bell Street."});
    }
    else if (mTrip.basementSearched && !mTrip.noticedJuneMissing)
    {
        mTrip.noticedJuneMissing = true;

        say({
            "NICO: June? I'm back.",

            "[The carriage is empty. June is gone.]",

            "NICO: She said she would keep the doors open.",

            "[Her thermos is sitting near the door.]",

            "[A faint sound comes from the next car.]",

            "NICO: Maybe she went that way. I should check."
        });
    }
    if (mTrip.arrivedFrom == LEVEL_D &&
        mTrip.foundReport &&
        !mTrip.chaseFinished)
    {
        mTrip.chaseFinished = true;

        // June has returned to her place near the platform door.
        mJune = stationary("assets/game/june.png", JUNE);

        say({
            "[Nico rushes into the first car.]",

            "[The door slides shut behind him.]",

            "[The footsteps stop on the other side.]",

            "NICO: Is it gone?",

            "[June is standing near the platform door.]",

            "JUNE: Nico? What happened?",

            "NICO: There was someone following me.",

            "NICO: I found the inspector's report.",

            "NICO: You asked Cal to meet you downstairs.",

            "JUNE: You don't understand what happened that night.",

            "NICO: Then tell me.",

            "JUNE: First, come over here.",

            "JUNE: You're safe now. Come over here."
        });
    }
}

void LevelA::finishedText()
{
    if (mJuneReturning && mJune)
    {
        mJune->setPosition(JUNE);
        mJune->setDirection(DOWN);
        mJuneReturning = false;
    }
    if (!mTrip.introRead)
    {
        mTrip.introRead = true;
        mFullScreen = false;
        playCue(gAudio.lid);
    }
    else if (mTrip.home)
        say({"LAST TRAIN HOME\nR   Play again         Esc   Quit"});
}

const char *LevelA::hint() const
{
    if (mTrip.chaseFinished && !mTrip.home && mJune && near(mJune->getPosition()))
        return "E: Talk to June";
    if (near(DOOR))
        return mTrip.rescued ? "Departure bell" : "Platform door";

    if (mTrip.basementSearched && near(THERMOS))
        return "E: Inspect June's thermos";

    if (mTrip.basementSearched && near(NEXT_CAR))
        return "E: Inspect the next car";

    if (!mTrip.basementSearched && mJune && near(mJune->getPosition()))
        return mTrip.returnedLid ? "June / holding the door lever" : "E: Talk to June";

    if (!mTrip.hasLid && near(LID))
        return "Something silver on the floor";

    if (near(BAG))
        return "Service bag under the seat";

    if (near(ROUTE))
        return "Route map";

    if (mTrip.basementSearched)
        return "Find June / check the next car";

    return "Last local / Bell Street";

    if (mTrip.chaseFinished) return "Talk to June / first car platform door";
}

void LevelA::interact()
{
    // Once an ending begins, wait for the player to restart or quit.
    if (mTrip.home)
        return;

    // After the chase, June's final conversation takes priority.
    if (mTrip.chaseFinished && mJune && near(mJune->getPosition()))
    {
        ask(
            "JUNE: I thought I saw someone on the platform.\n"
            "Will you come with me to look?",

            "1: Ask June to check       2: Stay with June"
        );

        return;
    }
    // After searching the basement, June has left her thermos behind.
    if (mTrip.basementSearched && near(THERMOS))
    {
        say({
            "[June's thermos is still warm.]",

            "NICO: She wouldn't leave this behind, would she?",

            "[A faded label is stuck to the bottom.]",

            "[The label reads: BELL STREET MAINTENANCE.]"
        });

        return;
    }

    // Enter the second car after searching the basement.
    if (mTrip.basementSearched && near(NEXT_CAR))
    {
        mGameState.nextSceneID = LEVEL_D;
        return;
    }
    if (near(DOOR))
    {
        if (mTrip.rescued)
        {
            if (mBoarding < 2) { say({"JUNE: Hang on. His coat's still in the door."}); return; }
            playCue(gAudio.chime);
            mTrip.home = true;
            mFullScreen = true;
            say({"[Both feet aboard. You ring the bell.]",
                 "CAL: When'd you start wearing Ma's ring?\nJUNE: Sit with me. We've got two stops.",
                 "NICO: Can you come downstairs when I get there?\nMOM: Yeah. I'll put shoes on."});
        }
        else if (mTrip.returnedLid) mGameState.nextSceneID = LEVEL_B;
        else say({"JUNE: Just a second. My lid's headed under the heater."});
    }
    else if (!mTrip.basementSearched && mJune && near(mJune->getPosition()))
    {
        if (mTrip.rescued) say({"JUNE: You give the signal this time.\nThe bell is beside the door."});
        else if (mTrip.knocks && !mTrip.toldJune)
        {
            mTrip.toldJune = true;

            say({
                "NICO: June, someone answered the phone.",
                "NICO: He said his name was Cal and that he's stuck downstairs.",
                "JUNE: Cal? Did he say anything else?",
                "NICO: He remembers the blackout, but he thinks it just happened.",
                "JUNE: That doesn't make sense. It's been years.",
                "NICO: He unlocked the service gate. I'm going to look for him.",
                "JUNE: Please be careful. I'll keep the train doors open."
            });
        }
        else if (mTrip.hasLid && !mTrip.returnedLid)
        {
            mTrip.returnedLid = true;
            mJune->resetMovement();
            mJune->setAIState(IDLE);
            mJuneReturning = true;
            mJune->setDirection(DOWN);

            say({
                "NICO: Excuse me. Is this your lid?",
                "JUNE: Oh, thank you. I was afraid it would roll under the seats.",
                "NICO: The edge is pretty dented.",
                "JUNE: My brother Cal used it to hammer a loose nail once.",
                "JUNE: He promised to replace it, but I kept it anyway.",
                "NICO: Is he here somewhere on the train with you?",
                "JUNE: I wish. He disappeared at this station years ago.",
                "NICO: Disappeared? What happened?",
                "JUNE: There was a blackout while he was working on \nmaintenance under the station.",
                "JUNE: I heard him over the radio, but then the connection went dead.",
                "JUNE: Tonight, I got a call. It sounded like him.",
                "JUNE: The call came from the old phone at Bell Street.",
                "NICO: So were you going to try to come here to find him?",
                "JUNE: I got on the last train, hoping I could find a way back.",
                "JUNE: I didn't expect it to stop here. This station has \nbeen closed for years.",
                "[June takes the lid and steps back to the door lever.]",
                "JUNE: I'll hold the doors so the train doesn't leave without us.",
                "JUNE: Could you check the phone on the platform for me?",
                "NICO: Sure. I'll see if it still works."
            });
        }
        else if (!mTrip.returnedLid)
            say({"JUNE:   Where did my lid roll off to ..."});
        else ask("JUNE:   What is it?", "1   Why this stop?       2   What should I look for?");
    }
    else if (near(LID) && !mTrip.hasLid && mLidRoll >= 1)
    {
        mTrip.hasLid = true;
        say({
            "[You pick up a dented thermos lid.]",
            "NICO: Maybe it belongs to the woman searching the aisle."
        });
    }
    else if (near(BAG))
    {
        if (!mTrip.hasFuse)
        {
            mTrip.hasFuse = true;
            say({
                "[Inside the service bag, you find a spare fuse.]",
                "[A strip of tape on it reads: PLATFORM PHONE.]",
                "NICO: This might be useful if the phone doesn't work."
            });
        }
        else say({"[The service bag is empty.]"});
    }
    else if (near(ROUTE))
    {
        say({
            "[A strip of old tape covers one stop on the route map.]",
            "NICO: I can still make out the name underneath... Bell Street.",
            "NICO: Why would they cover it if the train still stops here?"
        });
    }   
}

void LevelA::choose(int option)
{
    // Final choice after the inspector chase.
    if (mTrip.chaseFinished && !mTrip.endingChosen)
    {
        mTrip.endingChosen = true;
        mTrip.home = true;
        mFullScreen = true;

        if (option == 1)
        {
            // Ending 1: Nico sends June onto the platform.
            playCue(gAudio.chime);

            say({
                "NICO: I can't see the platform from here.\n"
                "Could you check for me?",

                "JUNE: Stay by the door. I'll be right back.",

                "[June steps onto the platform.]",

                "[Nico reaches for the departure bell.]",

                "JUNE: Nico? What are you doing?",

                "[He rings the bell. The doors close.]",

                "[As the train pulls away, Nico looks back.]",

                "[A figure in a dark coat stands behind June.]",

                "NICO: Mom... I'm coming home.",

                "GOOD ENDING: LAST TRAIN HOME"
            });
        }
        else
        {
            // Ending 2: Nico stays on the train with June.
            playCue(gAudio.chime);

            say({
                "NICO: I'm not going back out there.",

                "JUNE: That's all right. Stay with me.",

                "[June closes the platform door.]",

                "[The departure bell rings. The train begins to move.]",

                "NICO: What happened to Cal and the inspector?",

                "JUNE: They both wanted to leave.",

                "NICO: June... what did you do?",

                "[The lights go out.]",

                "JUNE: You should have left the report alone.",

                "[In the darkness, something metallic falls\n"
                "and rolls across the floor.]",

                "GAME OVER: Nico never makes it home.\nBAD ENDING: TWO STOPS FROM HOME"
            });
        }

        return;
    }
    if (option == 1)
        say({
            "NICO: How did the train stop at a closed station?",
            "JUNE: I don't know. When I worked this route, Bell Street was a \nregular stop.",
            "JUNE: After the blackout, they closed it and covered the \nname on the map.",
            "NICO: And tonight the train stopped here on its own?",
            "JUNE: It seems that way. I just hope the phone is still out there."
        });
    else 
    {
        say({
            "NICO: What should I look for on the platform?",
            "JUNE: There should be an old phone near the station booth.",
            "JUNE: If it still works, someone might answer when you pick it up.",
            "NICO: I'll check it out."
        });
    }
}

void LevelA::update(float seconds)
{
    Scene::update(seconds);
    if (!mTrip.introRead) return;
    if (mJune && !mTrip.returnedLid && mLines.empty() && mOptions.empty())
    {
        mJune->updateWander(seconds, mGameState.map, JUNE_SEARCH_SPOTS, 4);
    }
    mLidRoll = std::min(1.0f, mLidRoll + seconds * 1.4f);
    if (mCal) {
        mBoarding = std::min(2.0f, mBoarding + seconds);
        mCal->setPosition({308 - 8*mBoarding, 69 + 7*mBoarding});
    }
}

void LevelA::render()
{
    mGameState.map->render();
    DrawRectangle(ROUTE.x-4, ROUTE.y-6, 8, 5, {224,248,207,255});
    DrawRectangle(BAG.x-4, BAG.y-3, 9, 5, {155,94,67,255});
    if (!mTrip.hasLid)
    {
        int x = int(LID.x + (1-mLidRoll)*25);
        DrawRectangle(x-3, int(LID.y)-1, 6, 3, {7,24,33,255});
        DrawRectangle(x-2, int(LID.y)-2, 4, 2, {224,248,207,255});
    }
    if (mTrip.basementSearched)
    {
        // A small thermos left behind by June.
        DrawRectangle(
            int(THERMOS.x) - 2,
            int(THERMOS.y) - 4,
            4,
            7,
            {184, 205, 171, 255}
        );

        // Dark lid.
        DrawRectangle(
            int(THERMOS.x) - 2,
            int(THERMOS.y) - 5,
            4,
            2,
            {7, 24, 33, 255}
        );
    }
    if (mJune) mJune->render();
    if (mCal) mCal->render();
    mGameState.player->render();
}

void LevelA::shutdown()
{
    delete mJune; mJune = nullptr;
    delete mCal; mCal = nullptr;
    Scene::shutdown();
}