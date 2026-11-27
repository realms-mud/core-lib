//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private string Hardwin =
    "/areas/eledhel/northern-city/arena/characters/hardwin-vell.c";
private string Kesta =
    "/areas/eledhel/northern-city/arena/characters/kesta.c";
private string Ladder =
    "/areas/eledhel/northern-city/arena/quests/arena-ladder.c";

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    string source = objectp(resident) ? program_name(resident) : "";

    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        if (source == Hardwin && event == "beginArenaLadder")
        {
            handled = 1;
            object quest = load_object(Ladder);
            if (player->beginQuest(Ladder))
            {
                player->onStateChanged(quest, player->questState(Ladder));
                tell_object(player, "Your journal records " +
                    quest->name() + ".\n");
            }
            else
            {
                tell_object(player, "The Arena Ladder is already in your "
                    "journal or is not available.\n");
            }
        }
        else if (member(({ Hardwin, Kesta }), source) >= 0 &&
            member(({
                "takeStaffBout", "takeSpearBout", "offerBribe",
                "refuseBribe", "reportBribe", "acceptBribe",
                "takeSwordsmanBout", "takeFlailBout", "offerKestaBout",
                "acceptKestaBout", "declineKestaBout"
            }), event) >= 0)
        {
            handled = 1;
            object quest = load_object(Ladder);
            if (player->questIsActive(Ladder) &&
                quest->receiveEvent(player, event))
            {
                player->onStateChanged(quest, player->questState(Ladder));
            }
            else
            {
                tell_object(player, "You must choose to join the Arena "
                    "Ladder before entering a bout.\n");
            }
        }
    }
    return handled;
}
