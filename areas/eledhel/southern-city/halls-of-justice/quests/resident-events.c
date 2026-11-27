//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string QuestPath =
    "/areas/eledhel/southern-city/halls-of-justice/quests/"
    "broken-wheel.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    string residentPath = objectp(resident) ? program_name(resident) : "";

    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (residentPath ==
            "/areas/eledhel/southern-city/halls-of-justice/characters/"
            "petitioner.c" && event == "beginBrokenWheel")
        {
            handled = 1;
            if (player->beginQuest(QuestPath))
            {
                player->onStateChanged(load_object(QuestPath),
                    player->questState(QuestPath));
            }
        }
        else if ((residentPath ==
                "/areas/eledhel/southern-city/halls-of-justice/characters/"
                "petitioner.c" && event == "inspectBrokenWheel") ||
            (residentPath ==
                "/areas/eledhel/southern-city/characters/streets/halwen.c" &&
                event == "inspectWheelwrightMark") ||
            (residentPath ==
                "/areas/eledhel/southern-city/halls-of-justice/characters/"
                "melach.c" &&
                (event == "orderRepairWithoutDamages" ||
                    event == "settleSharedCosts")))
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
            }
        }
    }

    return handled;
}
