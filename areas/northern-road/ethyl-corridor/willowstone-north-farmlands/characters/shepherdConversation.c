//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Teren checks the gate rope "
        "before answering. @S@'The north fold bell has gone missing. "
        "Without it, I cannot call the ewes in from the outer pasture.'");
    addTopic("bell route", "@S@'Follow the narrow path west from the "
        "crossing. The gate is bent, wool is caught on the wall, and "
        "the old trough stands at the end of the fold.'");
    addTopic("survey accepted", "@D@Teren points out the path beyond "
        "the crofts. @S@'See what happened before you move anything.'");
    addTopicEvent("survey accepted", "willowstoneBeginFoldBell");
    addTopic("bell returned", "@D@Teren fastens the bell to a fresh "
        "strap. @S@'The flock can be called in before the evening "
        "mist settles.'");
    addTopicEvent("bell returned", "returnFoldBell");
    addResponse("first conversation", "What happened to the fold bell?",
        "@D@You ask about the missing bell.");
    addResponseTopic("first conversation",
        "What happened to the fold bell?", "bell route");
    addResponse("bell route", "I will follow the path and look.",
        "@D@You agree to inspect the gate, wall, and old trough.");
    addResponseTopic("bell route", "I will follow the path and look.",
        "survey accepted");
    addResponse("first conversation", "I found the bell.",
        "@D@You tell Teren what you found at the old trough.");
    addResponsePrerequisite("first conversation", "I found the bell.",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/northern-road/ethyl-corridor/"
                    "willowstone-north-farmlands/quests/fold-bell.c",
                "value":"bell found"
            ])
        ]));
    addResponseTopic("first conversation", "I found the bell.",
        "bell returned");
}
