//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string QuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/"
    "rain-in-physic-garden.c";
private string RatSeasonQuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/rat-season.c";
private string WatsWayOutQuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/wats-way-out.c";

/////////////////////////////////////////////////////////////////////////////
private void resolveRatSeason(object player, string event)
{
    if (player->questIsActive(RatSeasonQuestPath))
    {
        object quest = load_object(RatSeasonQuestPath);
        if (quest->receiveEvent(player, event))
        {
            player->onStateChanged(quest,
                player->questState(RatSeasonQuestPath));
        }
        else
        {
            tell_object(player, "Sabeth asks you to follow the rat tracks "
                "and inspect the bread cache before choosing.\n");
        }
    }
    else
    {
        tell_object(player, "Sabeth has not asked you to investigate "
            "the rats yet.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
private void handleWatsWayOut(object player, string event,
    string noQuestMessage)
{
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
            tell_object(player, "First find Wat in the outfall rooms, "
                "then bring him to a safe destination.\n");
        }
    }
    else
    {
        tell_object(player, noQuestMessage);
    }
}

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    string residentPath = objectp(resident) ? program_name(resident) : "";

    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        residentPath ==
            "/areas/eledhel/under-city/southern-drains/characters/"
            "mother-ottilie.c")
    {
        if (event == "beginRainReview")
        {
            handled = 1;
            if (player->beginQuest(QuestPath))
            {
                player->onStateChanged(load_object(QuestPath),
                    player->questState(QuestPath));
            }
        }
        else if (event == "breakTheDam" || event == "fitSharedSluice")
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
                    tell_object(player, "Ottilie asks you to inspect the "
                        "tallies and sump before choosing a repair.\n");
                }
            }
        }
    }
    else if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        residentPath ==
            "/areas/eledhel/under-city/southern-drains/characters/"
            "sabeth.c")
    {
        if (event == "beginRatSeason")
        {
            handled = 1;
            if (player->beginQuest(RatSeasonQuestPath))
            {
                player->onStateChanged(load_object(RatSeasonQuestPath),
                    player->questState(RatSeasonQuestPath));
            }
        }
        else if (event == "tellSabeth" || event == "warnFeeders")
        {
            handled = 1;
            resolveRatSeason(player, event);
        }
        else if (event == "beginWatRescue")
        {
            handled = 1;
            if (player->beginQuest(WatsWayOutQuestPath))
            {
                player->onStateChanged(load_object(WatsWayOutQuestPath),
                    player->questState(WatsWayOutQuestPath));
            }
        }
        else if (event == "takeWatToSabeth")
        {
            handled = 1;
            handleWatsWayOut(player, event,
                "Sabeth has not asked you to find Wat yet.\n");
        }
    }
    else if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        residentPath ==
            "/areas/eledhel/under-city/southern-drains/characters/wat.c" &&
        event == "findWat")
    {
        handled = 1;
        handleWatsWayOut(player, event,
            "Ask Sabeth for help before approaching Wat.\n");
    }

    return handled;
}
