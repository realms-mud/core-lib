//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Daereth =
    "/areas/northern-road/north-gate/characters/daereth.c";
private string Edwy =
    "/areas/northern-road/north-gate/lead-cut/characters/"
    "edwy-pruett.c";
private string Quest =
    "/areas/northern-road/north-gate/lead-cut/quests/"
    "lead-on-the-roofs.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        string source = program_name(resident);
        if (source == Daereth && event == "northGateBeginLeadOnRoofs")
        {
            handled = 1;
            if (player->beginQuest(Quest))
            {
                player->onStateChanged(load_object(Quest),
                    player->questState(Quest));
                tell_object(player, "Your journal records Lead on the roofs."
                    "\n");
            }
            else
            {
                tell_object(player, "Lead on the roofs is already in your "
                    "journal or is not available.\n");
            }
        }
        else if (source == Edwy &&
            member(({ "turnEdwyIn", "tradeForIanto" }),
                event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "Find the outfall and the roof-lead "
                    "cache before deciding Edwy's fate.\n");
            }
        }
    }
    return handled;
}
