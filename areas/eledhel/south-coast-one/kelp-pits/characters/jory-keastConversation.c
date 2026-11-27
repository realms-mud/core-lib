//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Jory watches the tide line, "
        "quiet until you ask about the old ambush.");
    addTopic("ambush night", "@D@Jory stares past the pits. @S@'Seven "
        "came out of the trees. Six went back. One stayed to watch it "
        "burn. I saw a boy with a spear leave the fire last. I never "
        "learned his name.'");
    addTopicEvent("ambush night", "recordJoryTestimony");
    addTopicPrerequisite("ambush night", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"started"
        ])
    ]));
    addResponse("first conversation",
        "What do you remember about the ambush?",
        "@D@You ask Jory what he witnessed.");
    addResponsePrerequisite("first conversation",
        "What do you remember about the ambush?",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"started"
            ])
        ]));
    addResponseTopic("first conversation",
        "What do you remember about the ambush?", "ambush night");
}
