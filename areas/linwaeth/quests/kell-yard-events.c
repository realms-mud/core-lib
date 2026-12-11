//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string questPath = "/areas/linwaeth/quests/kell-yard.c";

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
        tell_object(player, "The public tally does not support that "
            "conclusion yet.\n");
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
        if (source == "/areas/linwaeth/characters/petra-locke.c" &&
            event == "beginKellYard")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records Kell's Yard. "
                    "The public tally is only a starting point.\n");
            }
            else
            {
                tell_object(player, "Kell's Yard is already in your "
                    "journal or is not available.\n");
            }
        }
        else if (source == "/areas/linwaeth/characters/petra-locke.c" &&
            event == "confirmLocalEvidence")
        {
            handled = 1;
            progressQuest(player, event);
        }
    }
    return handled;
}
