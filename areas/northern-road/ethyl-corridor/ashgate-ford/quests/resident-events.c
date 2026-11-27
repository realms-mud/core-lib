//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Tarin =
    "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
    "characters/tarin-venn.c";
private string Quest =
    "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/ford-gauge.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Tarin)
    {
        if (event == "ashgateBeginGauge")
        {
            handled = 1;
            if (player->beginQuest(Quest))
            {
                player->onStateChanged(load_object(Quest),
                    player->questState(Quest));
                tell_object(player, "Your quest journal now records " +
                    load_object(Quest)->name() + ".\n");
            }
            else
            {
                tell_object(player, "That assignment is already in your "
                    "journal or is not available to you.\n");
            }
        }
        else if (member(({ "resetGaugeMarker", "postHighWaterWarning" }),
            event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "You must finish measuring the ford "
                    "before settling the matter.\n");
            }
        }
    }
    return handled;
}
