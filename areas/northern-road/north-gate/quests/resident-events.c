//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Clemence =
    "/areas/northern-road/north-gate/market-gardens/characters/clemence.c";
private string Quest =
    "/areas/northern-road/north-gate/quests/water-for-gardens.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Clemence)
    {
        if (event == "northGateBeginWater")
        {
            handled = 1;
            if (player->beginQuest(Quest))
            {
                player->onStateChanged(load_object(Quest),
                    player->questState(Quest));
                tell_object(player, "Your journal records " +
                    load_object(Quest)->name() + ".\n");
            }
            else
            {
                tell_object(player, "That garden-water assignment is "
                    "already in your journal or is not available.\n");
            }
        }
        else if (member(({ "postSharedTurn", "reportNightAdjustment" }),
            event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "Bring Clemence the full account "
                    "before deciding the water turn.\n");
            }
        }
    }
    return handled;
}
