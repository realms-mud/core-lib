//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
private string questPath =
    "/areas/eledhel/northern-city/museum/quests/"
    "weeping-figurehead.c";
private string grubbPath =
    "/areas/eledhel/northern-city/museum/characters/grubb.c";
private string curatorPath =
    "/areas/eledhel/northern-city/characters/museum-curator.c";

/////////////////////////////////////////////////////////////////////////////
private int progressQuest(object player, string event)
{
    int progressed = 0;
    object quest = load_object(questPath);

    if (player->questIsActive(questPath) &&
        quest->receiveEvent(player, event))
    {
        progressed = 1;
        player->onStateChanged(quest, player->questState(questPath));
    }
    else
    {
        tell_object(player, "The preceding part of The Weeping Figurehead "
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
        if (source == grubbPath && event == "beginWeepingFigurehead")
        {
            handled = 1;
            object quest = load_object(questPath);
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(quest, player->questState(questPath));
                tell_object(player, "Your journal records The Weeping "
                    "Figurehead. Watch through a storm, then inspect the "
                    "roof walk above the harbor gallery.\n");
            }
            else
            {
                tell_object(player, "The figurehead investigation is "
                    "already in your journal.\n");
            }
        }
        else if (source == grubbPath &&
            member(({ "watchThroughStorm", "inspectSkylight" }), event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
        else if (source == curatorPath &&
            member(({ "repairSkylight", "preserveFigurehead" }), event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
    }
    return handled;
}
