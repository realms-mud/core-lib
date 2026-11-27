//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string AlanaPath =
    "/areas/argalen-keep/characters/alana/alana.c";
private string RavenQuest =
    "/areas/argalen-keep/quests/raven-is-missing.c";
private mapping questEvents = ([
    "findRaven":1,
    "returnRaven":1,
    "askHalgaladh":1
]);

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident) &&
        program_name(resident) == AlanaPath)
    {
        if (event == "beginRavenMissing")
        {
            handled = 1;
            object quest = load_object(RavenQuest);
            if (player->beginQuest(RavenQuest))
            {
                player->onStateChanged(quest, player->questState(RavenQuest));
                tell_object(player, "Your quest journal now records " +
                    quest->name() + ".\n");
            }
            else
            {
                tell_object(player, "Alana's search is already in your "
                    "journal or is no longer available.\n");
            }
        }
        else if (member(questEvents, event) >= 0)
        {
            handled = 1;
            if (player->questIsActive(RavenQuest) &&
                load_object(RavenQuest)->receiveEvent(player, event))
            {
                player->onStateChanged(load_object(RavenQuest),
                    player->questState(RavenQuest));
            }
            else
            {
                tell_object(player, "You need Alana's raven search in "
                    "your journal before following this clue.\n");
            }
        }
    }
    return handled;
}
