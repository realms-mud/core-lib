//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Naven =
    "/areas/northern-road/ethyl-corridor/willowweir/crofts/yard-keeper.c";
private string Quest =
    "/areas/northern-road/ethyl-corridor/willowweir/quests/water-turn.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Naven)
    {
        if (event == "willowweirBeginWater")
        {
            handled = 1;
            if (player->beginQuest(Quest))
            {
                player->onStateChanged(load_object(Quest),
                    player->questState(Quest));
                tell_object(player, "Your quest journal now records " +
                    load_object(Quest)->name() + ".\n");
            }
            else
            {
                tell_object(player, "That assignment is already in your "
                    "journal or is not available to you.\n");
            }
        }
        else if (member(({ "repairCommonDitch", "setWaterRotation" }),
            event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "You must finish tracing the water "
                    "before settling the matter.\n");
            }
        }
    }
    return handled;
}
