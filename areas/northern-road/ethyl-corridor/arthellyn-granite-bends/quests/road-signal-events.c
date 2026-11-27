//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Signaler =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "characters/mairen-thal.c";
private string Quest =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "quests/bend-signal.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Signaler)
    {
        if (event == "beginBendSignalSurvey")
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
                tell_object(player, "That signal survey is already in "
                    "your journal or is not available to you.\n");
            }
        }
        else if (member(({ "raiseUpperSignal", "holdTraffic" }),
            event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "Mairen needs the complete signal "
                    "survey before settling the road mark.\n");
            }
        }
    }
    return handled;
}
