//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string QuestPath =
    "/areas/eledhel/southern-city/quests/pier-three-lamp.c";

/////////////////////////////////////////////////////////////////////////////
private void resolveLampQuest(object player, string event)
{
    if (player->questIsActive(QuestPath))
    {
        object quest = load_object(QuestPath);
        if (quest->receiveEvent(player, event))
        {
            player->onStateChanged(quest, player->questState(QuestPath));
        }
        else
        {
            tell_object(player, "First investigate the lamp at the end "
                "of pier three.\n");
        }
    }
    else
    {
        tell_object(player, "Irielle has not asked you to investigate "
            "the pier-three lamp.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    string residentPath = objectp(resident) ? program_name(resident) : "";

    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (residentPath ==
            "/areas/eledhel/southern-city/characters/streets/irielle.c" &&
            event == "beginPierLampInquiry")
        {
            handled = 1;
            if (player->beginQuest(QuestPath))
            {
                player->onStateChanged(load_object(QuestPath),
                    player->questState(QuestPath));
            }
        }
        else if (residentPath ==
            "/areas/eledhel/southern-city/characters/streets/irielle.c" &&
            event == "keepTarenSecret")
        {
            handled = 1;
            resolveLampQuest(player, event);
        }
        else if (residentPath ==
            "/areas/eledhel/southern-city/characters/docks/faler.c" &&
            event == "reportPierLamp")
        {
            handled = 1;
            resolveLampQuest(player, event);
        }
        else if (residentPath ==
            "/areas/eledhel/southern-city/characters/sister-caelwen.c" &&
            event == "makePierLampChurchLight")
        {
            handled = 1;
            resolveLampQuest(player, event);
        }
    }

    return handled;
}
