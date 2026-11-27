//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Tessaly =
    "/areas/eledhel/central-city/characters/widow-tessaly.c";
private string Haldis =
    "/areas/eledhel/central-city/characters/registrar-haldis.c";
private string Quest =
    "/areas/eledhel/central-city/quests/struck-from-the-roll.c";
private string *resolutions = ({
    "restoreWallRollPlace",
    "arrangeFairHouseSale",
    "exposeHouseClaim"
});

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (program_name(resident) == Tessaly &&
            event == "centralCityBeginRoll")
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
                tell_object(player, "That appeal is already in your "
                    "journal or is not available to you.\n");
            }
        }
        else if (program_name(resident) == Haldis &&
            member(resolutions, event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "Haldis needs the Roll entry, "
                    "copying slip, marriage letter, and claim notice "
                    "before she can decide the appeal.\n");
            }
        }
    }
    return handled;
}
