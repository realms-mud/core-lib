//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Warden =
    "/areas/northern-road/hrondil-approaches/characters/"
    "beacon-warden-sefa.c";
private string Quest =
    "/areas/northern-road/hrondil-approaches/quests/tor-beacon.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Warden)
    {
        if (event == "beginTorBeacon")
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
                tell_object(player, "That assignment is already in your "
                    "journal or is not available to you.\n");
            }
        }
        else if (event == "recordBeaconForBasil" ||
            event == "lightBeaconForSefa")
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "Inspect the beacon before choosing "
                    "what to do with the finding.\n");
            }
        }
    }
    return handled;
}
