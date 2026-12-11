//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string questPath =
    "/areas/eledhel/hadrath/quests/false-tally.c";

private mapping progressEvents = ([
    "/areas/eledhel/hadrath/characters/madoc.c":
        ({ "inspectTallyPens" }),
    "/areas/eledhel/hadrath/characters/wyn.c":
        ({ "secureTallyWitness" }),
    "/areas/eledhel/hadrath/characters/emrys.c":
        ({ "compareKeepLedger" }),
    "/areas/eledhel/hadrath/characters/thalen.c":
        ({ "dismissQuartermaster", "arrangeRestitution" })
]);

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
        tell_object(player, "You need the preceding evidence before "
            "that report will be accepted.\n");
    }
    return progressed;
}

private int beginFromRouteEvidence(object player, string event)
{
    int progressed = 0;
    if (!player->questIsActive(questPath) && player->beginQuest(questPath))
    {
        player->onStateChanged(load_object(questPath),
            player->questState(questPath));
        tell_object(player, "Your journal records The False Tally."
            "\n");
    }
    if (player->questIsActive(questPath))
    {
        progressed = load_object(questPath)->receiveEvent(player, event);
    }
    if (!progressed)
    {
        tell_object(player, "The False Tally needs its preceding evidence "
            "before this record can advance it.\n");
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
        if (source == "/areas/eledhel/hadrath/characters/daerwen.c" &&
            event == "hadrathBeginFalseTally")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records The False Tally."
                    "\n");
            }
            else
            {
                tell_object(player, "The False Tally is already in your "
                    "journal or is not available.\n");
            }
        }
        else if (member(progressEvents, source) &&
            member(progressEvents[source], event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
        else if (source ==
            "/areas/eledhel/south-rural-route-10/characters/hywel.c" &&
            event == "recordCountHouseEvidence")
        {
            handled = 1;
            beginFromRouteEvidence(player, event);
        }
        else if (source ==
            "/areas/eledhel/south-rural-route-11/characters/jem.c" &&
            event == "recordLlenadurEvidence")
        {
            handled = 1;
            beginFromRouteEvidence(player, event);
        }
    }
    return handled;
}
