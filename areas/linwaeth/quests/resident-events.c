//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string questPath = "/areas/linwaeth/quests/black-beam.c";

private mapping progressEvents = ([
    "/areas/linwaeth/characters/johan-younger.c": ({ "braceBeam" }),
    "/areas/linwaeth/characters/doran.c":
        ({ "openOldCellar", "findChildKnife" }),
    "/areas/linwaeth/characters/hesta.c":
        ({ "keepKnife", "returnKnifeToHesta", "sendKnifeWithCass" })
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
        tell_object(player, "The preceding part of the Black Beam story "
            "is unfinished.\n");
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
        if (source == "/areas/linwaeth/characters/hesta.c" &&
            event == "beginBlackBeam")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records The Black Beam.\n");
            }
            else
            {
                tell_object(player, "The Black Beam is already in your "
                    "journal or is not available.\n");
            }
        }
        else if (member(progressEvents, source) &&
            member(progressEvents[source], event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
    }
    return handled;
}
