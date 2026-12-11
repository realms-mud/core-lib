//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string questPath =
    "/areas/linwaeth/quests/winter-for-the-camp.c";

private mapping progressEvents = ([
    "/areas/linwaeth/characters/mother-juno.c": ({ "countCamp" }),
    "/areas/linwaeth/characters/brannoc-half-hand.c":
        ({ "presentCount", "winterInShed", "moveToCoastRoad",
            "exposeKellCrates" })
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
        tell_object(player, "The preceding part of the winter plan "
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
        if (source == "/areas/linwaeth/characters/lorcan-hale.c" &&
            event == "beginWinterForCamp")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records Winter for "
                    "the Camp.\n");
            }
            else
            {
                tell_object(player, "Winter for the Camp is already in "
                    "your journal or is not available.\n");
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
