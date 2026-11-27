//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Mairen =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "characters/mairen-thal.c";
private string Ilsa =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "characters/ilsa-garth.c";
private string Wenlo =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "characters/wenlo-garth.c";
private string Ferrin =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "characters/ferrin-ash.c";
private string SignalQuest =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "quests/bend-signal.c";
private string Quest =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "quests/lower-pin.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    object quest;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (program_name(resident) == Mairen &&
            event == "beginLowerPin")
        {
            handled = 1;
            if (player->questIsCompleted(SignalQuest) &&
                player->beginQuest(Quest))
            {
                player->onStateChanged(load_object(Quest),
                    player->questState(Quest));
                tell_object(player, "Your journal records " +
                    load_object(Quest)->name() + ".\n");
            }
            else
            {
                tell_object(player, "Mairen needs the completed signal "
                    "survey before she can trace the lower pin.\n");
            }
        }
        else if (player->questIsActive(Quest))
        {
            quest = load_object(Quest);
            if (program_name(resident) == Ilsa &&
                event == "recordIlsaTestimony")
            {
                handled = 1;
                if (!quest->receiveEvent(player, event))
                {
                    tell_object(player, "Ilsa will speak after you "
                        "connect the split pin to the quarry paint.\n");
                }
            }
            else if (program_name(resident) == Wenlo &&
                member(({ "confrontWenlo", "persuadeConfession" }),
                    event) >= 0)
            {
                handled = 1;
                if (!quest->receiveEvent(player, event))
                {
                    tell_object(player, "Wenlo will answer after you "
                        "have heard Ilsa's account.\n");
                }
            }
            else if (program_name(resident) == Ferrin &&
                event == "forgeLowerPin")
            {
                handled = 1;
                if (!quest->receiveEvent(player, event))
                {
                    tell_object(player, "Ferrin needs the quarry "
                        "account before he can forge a replacement pin.\n");
                }
            }
            else if (program_name(resident) == Mairen &&
                member(({ "reportWenlo", "keepSecret" }), event) >= 0)
            {
                handled = 1;
                if (!quest->receiveEvent(player, event))
                {
                    tell_object(player, "Mairen needs the full account "
                        "before she can close the repair.\n");
                }
            }
        }
    }
    return handled;
}
