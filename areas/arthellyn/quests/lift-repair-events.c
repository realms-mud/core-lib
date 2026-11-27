//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Corven =
    "/areas/arthellyn/characters/lift-engineer.c";
private string Quest = "/areas/arthellyn/quests/lifts-last-pin.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    int repairReady = 0;
    object quest;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Corven)
    {
        if (event == "beginLiftPinRepair")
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
                tell_object(player, "Corven has already given you the "
                    "lift inspection, or it is not available now.\n");
            }
        }
        else if (member(({ "flushAndReplace", "replacePinOnly" }),
            event) >= 0)
        {
            handled = 1;
            quest = load_object(Quest);
            if (player->questIsActive(Quest))
            {
                repairReady = player->questState(Quest) == "ready";
                if (!repairReady)
                {
                    repairReady =
                        quest->receiveEvent(player, "prepareRepair");
                }
            }
            if (!repairReady || !quest->receiveEvent(player, event))
            {
                tell_object(player, "Corven needs the counterweight, "
                    "rail, and silt checks before fitting a pin.\n");
            }
        }
        else if (event == "prepareRepair")
        {
            handled = 1;
            quest = load_object(Quest);
            if (!player->questIsActive(Quest) ||
                !quest->receiveEvent(player, event))
            {
                tell_object(player, "Corven needs the counterweight, "
                    "rail, and silt checks before fitting a pin.\n");
            }
        }
    }
    return handled;
}
