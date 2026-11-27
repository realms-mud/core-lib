//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Erien =
    "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
    "characters/erien-pell.c";
private string Quest =
    "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
    "quests/spring-bank.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == Erien)
    {
        if (event == "beginSpringBankSurvey")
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
        else if (member(({ "reportSpringBank", "moveSpringTrough",
            "rotateSpringGrazing" }), event) >= 0)
        {
            handled = 1;
            if (!player->questIsActive(Quest) ||
                !load_object(Quest)->receiveEvent(player, event))
            {
                tell_object(player, "You must finish tracing the spring "
                    "bank before agreeing on a remedy.\n");
            }
        }
    }
    return handled;
}
