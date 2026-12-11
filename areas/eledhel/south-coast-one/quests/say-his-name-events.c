//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string questPath =
    "/areas/eledhel/south-coast-one/quests/say-his-name.c";

private int progressQuest(object player, string event)
{
    int progressed = 0;
    if (player->questIsActive(questPath) &&
        load_object(questPath)->receiveEvent(player, event))
    {
        progressed = 1;
    }
    if (!progressed)
    {
        tell_object(player, "The preceding part of Say His Name is "
            "unfinished.\n");
    }
    return progressed;
}

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        string source = program_name(resident);
        if (source ==
            "/areas/eledhel/south-coast-one/characters/hanna-lendral.c" &&
            event == "beginSayHisName")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records Say His Name. "
                    "Jory's memory comes before Brannoc's answer.\n");
            }
            else
            {
                tell_object(player, "Say His Name is already in your "
                    "journal or is not available.\n");
            }
        }
        else if (source ==
            "/areas/eledhel/south-coast-one/kelp-pits/characters/"
            "jory-keast.c" && event == "recordJoryTestimony")
        {
            handled = 1;
            progressQuest(player, event);
        }
        else if (source ==
            "/areas/linwaeth/characters/brannoc-half-hand.c" &&
            member(({ "recordBrannocResponse", "brannocAgreesToCairn",
                "brannocLeavesLinwaeth" }), event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
        else if (source ==
            "/areas/eledhel/south-coast-one/characters/"
            "sergeant-brice-calder.c" &&
            member(({ "calderStandsAside", "calderArrestsBrannoc" }),
                event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
        else if (source ==
            "/areas/eledhel/south-coast-one/characters/hanna-lendral.c" &&
            event == "recordHannaPeace")
        {
            handled = 1;
            progressQuest(player, event);
        }
    }
    return handled;
}
