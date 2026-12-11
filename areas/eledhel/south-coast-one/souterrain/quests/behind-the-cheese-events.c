//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string questPath =
    "/areas/eledhel/south-coast-one/souterrain/quests/"
    "behind-the-cheese.c";
private string lowennaPath =
    "/areas/eledhel/south-coast-one/souterrain/characters/lowenna.c";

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
        tell_object(player, "The preceding part of Behind the Cheese is "
            "unfinished.\n");
    }
    return progressed;
}

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == lowennaPath)
    {
        if (event == "beginBehindTheCheese")
        {
            handled = 1;
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
                tell_object(player, "Your journal records Behind the "
                    "Cheese. Explore the old passage and decide whether "
                    "the niche should remain sealed.\n");
            }
            else
            {
                tell_object(player, "Behind the Cheese is already in "
                    "your journal or is not available.\n");
            }
        }
        else if (member(({ "recordSecondPassage", "examineNiche",
            "leaveNicheSealed", "openNiche" }), event) >= 0)
        {
            handled = 1;
            progressQuest(player, event);
        }
    }
    return handled;
}
