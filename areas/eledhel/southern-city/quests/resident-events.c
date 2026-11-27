//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string QuestPath =
    "/areas/eledhel/southern-city/quests/a-name-at-the-gate.c";
private string WatsWayOutQuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/wats-way-out.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    string residentPath = objectp(resident) ? program_name(resident) : "";

    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (residentPath ==
            "/areas/eledhel/southern-city/characters/odrel-vanne.c" &&
            event == "beginGateIntroduction")
        {
            handled = 1;
            if (player->beginQuest(QuestPath))
            {
                player->onStateChanged(load_object(QuestPath),
                    player->questState(QuestPath));
            }
        }
        else if (residentPath ==
            "/areas/eledhel/southern-city/characters/odrel-vanne.c" &&
            event == "shareGateRumor")
        {
            handled = 1;
            if (player->questState(QuestPath) == "vouched for Carn")
            {
                tell_object(player, "Odrel shares a useful tip: the Wall "
                    "Yard bakery opens before the morning gate change. "
                    "He has also marked your name as known at the gate.\n");
            }
            else
            {
                tell_object(player, "Odrel says, 'Earn a line in my "
                    "ledger first, then I will pass on a word or two.'\n");
            }
        }
        else if ((residentPath ==
                "/areas/eledhel/southern-city/characters/streets/halwen.c" &&
                event == "deliverWheelChit") ||
            (residentPath ==
                "/areas/eledhel/southern-city/characters/docks/faler.c" &&
                event == "deliverBerthChit") ||
            (residentPath ==
                "/areas/eledhel/southern-city/halls-of-justice/characters/"
                "judge-clerk.c" && event == "recordPetitionReceipt") ||
            (residentPath ==
                "/areas/eledhel/southern-city/characters/streets/carn.c" &&
                (event == "deliverCarnReceipt" ||
                    event == "payCarnLevy" ||
                    event == "vouchForCarn" ||
                    event == "reportCarnLevy")))
        {
            handled = 1;
            if (player->questIsActive(QuestPath))
            {
                if (event != "payCarnLevy" || player->Money() >= 10)
                {
                    object quest = load_object(QuestPath);
                    if (quest->receiveEvent(player, event))
                    {
                        if (event == "payCarnLevy")
                        {
                            player->addMoney(-10);
                        }
                        player->onStateChanged(quest,
                            player->questState(QuestPath));
                    }
                    else
                    {
                        tell_object(player, "The chits must be completed "
                            "in order before this can be settled.\n");
                    }
                }
                else
                {
                    tell_object(player, "You do not have ten coins to pay "
                        "Carn's levy.\n");
                }
            }
            else
            {
                tell_object(player, "Odrel must issue the service chits "
                    "before anyone can record them.\n");
            }
        }
        else if (residentPath ==
            "/areas/eledhel/southern-city/halls-of-justice/characters/"
            "judge-clerk.c" && event == "takeWatToHalls")
        {
            handled = 1;
            if (player->questIsActive(WatsWayOutQuestPath))
            {
                object quest = load_object(WatsWayOutQuestPath);
                if (quest->receiveEvent(player, event))
                {
                    player->onStateChanged(quest,
                        player->questState(WatsWayOutQuestPath));
                }
                else
                {
                    tell_object(player, "Averin asks you to find Wat in "
                        "the outfall rooms before recording his account.\n");
                }
            }
            else
            {
                tell_object(player, "Averin needs Wat's account before "
                    "opening a witness record.\n");
            }
        }
        else if (residentPath ==
            "/areas/eledhel/southern-city/characters/docks/"
            "old-skipper.c" && event == "beginWatRescue")
        {
            handled = 1;
            if (player->beginQuest(WatsWayOutQuestPath))
            {
                player->onStateChanged(load_object(WatsWayOutQuestPath),
                    player->questState(WatsWayOutQuestPath));
            }
        }
    }

    return handled;
}
