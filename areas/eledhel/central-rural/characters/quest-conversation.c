//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void gateQuestResponse(string topic, string response,
    string quest, string state)
{
    addResponsePrerequisite(topic, response, ([
        "local assignment":([
            "type":"quest state",
            "state key":"/areas/eledhel/central-rural/quests/" +
                quest + ".c",
            "value":state
        ])
    ]));
}
