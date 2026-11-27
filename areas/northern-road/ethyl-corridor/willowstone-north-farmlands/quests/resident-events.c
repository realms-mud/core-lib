//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Shepherd =
    "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
    "characters/shepherd.c";
private string Quest =
    "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
    "quests/fold-bell.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Shepherd)
    {
        if (event == "willowstoneBeginFoldBell")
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
                tell_object(player, "That assignment is already in your "
                    "journal or is not available to you.\n");
            }
        }
        else if (event == "returnFoldBell")
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, "returnBell"))
            {
                tell_object(player, "You have not yet found the fold "
                    "bell.\n");
            }
        }
    }
    return handled;
}
