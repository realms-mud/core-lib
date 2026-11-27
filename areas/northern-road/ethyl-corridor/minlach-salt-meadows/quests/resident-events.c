//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string residentPath =
    "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/characters/"
    "ebba-lark.c";
private string questPath =
    "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/quests/"
    "the-tally-and-the-smoke.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == residentPath)
    {
        if (event == "minlachBeginLowRoad")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records The Tally and "
                    "the Smoke.\n");
            }
        }
        else if (player->questIsActive(questPath) &&
            load_object(questPath)->receiveEvent(player, event, resident))
        {
            handled = 1;
        }
    }
    return handled;
}
