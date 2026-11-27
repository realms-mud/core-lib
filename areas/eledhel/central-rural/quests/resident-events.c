//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
private mapping starts = ([
    "beginIron": ({
        "/areas/eledhel/central-rural/characters/bennic/bennic.c",
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c"
    }),
    "beginMeasure": ({
        "/areas/eledhel/central-rural/characters/nessa/nessa.c",
        "/areas/eledhel/central-rural/quests/a-thumb-short.c"
    }),
    "beginGateBread": ({
        "/areas/eledhel/central-rural/characters/ama/ama.c",
        "/areas/eledhel/central-rural/quests/gate-bread.c"
    })
]);

private mapping investigations = ([
    "inspectBrokenShare":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "compareMillPin":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "readRoadSlate":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "readTallyBoard":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "findIronCache":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "confirmCacheRuts":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "compareLedgers":
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
    "testCommonMeasure":
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
    "traceRimBand":
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
    "announceMeasureShort":
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
    "settleMeasureQuietly":
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
    "reportIronCarriers":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "helpJory":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "keepIron":
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
    "findCartTrouble":
        "/areas/eledhel/central-rural/quests/gate-bread.c",
    "helpPera":
        "/areas/eledhel/central-rural/quests/gate-bread.c",
    "hurryToGate":
        "/areas/eledhel/central-rural/quests/gate-bread.c"
]);

/////////////////////////////////////////////////////////////////////////////
public varargs int receiveEvent(object resident, string event, object player)
{
    int handled = 0;
    if (objectp(player) && objectp(resident) &&
        environment(player) == environment(resident))
    {
        string source = program_name(resident);
        if (member(starts, event) &&
            source == starts[event][0])
        {
            handled = 1;
            string questPath = starts[event][1];
            object quest = load_object(questPath);
            if (player->beginQuest(questPath))
            {
                player->onStateChanged(quest, player->questState(questPath));
                tell_object(player, "Your journal records " +
                    quest->name() + ".\n");
            }
            else
            {
                tell_object(player, "That farm investigation is already "
                    "in your journal or is not available.\n");
            }
        }
        else if (member(investigations, event))
        {
            handled = 1;
            string questPath = investigations[event];
            if (player->questIsActive(questPath) &&
                load_object(questPath)->receiveEvent(player, event))
            {
                player->onStateChanged(load_object(questPath),
                    player->questState(questPath));
            }
            else
            {
                tell_object(player, "You need the related farm "
                    "investigation in your journal first.\n");
            }
        }
    }
    return handled;
}
