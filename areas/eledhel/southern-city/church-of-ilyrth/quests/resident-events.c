//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string QuestPath =
    "/areas/eledhel/southern-city/church-of-ilyrth/quests/"
    "cistern-morning-measure.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    string residentPath = objectp(resident) ? program_name(resident) : "";

    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        residentPath ==
            "/areas/eledhel/southern-city/characters/sister-caelwen.c")
    {
        if (event == "beginCisternMeasure")
        {
            handled = 1;
            if (player->beginQuest(QuestPath))
            {
                player->onStateChanged(load_object(QuestPath),
                    player->questState(QuestPath));
            }
        }
        else if (event == "fileCisternMeasure")
        {
            handled = 1;
            if (player->questIsActive(QuestPath))
            {
                object quest = load_object(QuestPath);
                if (quest->receiveEvent(player, event))
                {
                    player->onStateChanged(quest,
                        player->questState(QuestPath));
                }
                else
                {
                    tell_object(player, "Caelwen asks you to read the "
                        "cistern gauge before filing a measurement.\n");
                }
            }
            else
            {
                tell_object(player, "Caelwen has not asked you to record "
                    "the cistern reading.\n");
            }
        }
    }

    return handled;
}
