//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

private string questStateKey =
    "/areas/eledhel/northern-city/museum/quests/"
    "weeping-figurehead.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Grubb checks the roof hatch "
        "before answering. @S@'I am not superstitious. I just don't "
        "turn my back on the figurehead.'");
    addTopic("weeping figurehead", "@S@'On storm nights, clear drops "
        "run down its face. Visitors call it the weeping maid. Watch "
        "one storm through and see for yourself.'");
    addTopicEvent("weeping figurehead", "beginWeepingFigurehead");
    addTopic("storm watch", "@D@You kept watch through a storm. Spray "
        "rattled against the museum roof, and the figurehead's face "
        "was wet by morning.");
    addTopicEvent("storm watch", "watchThroughStorm");
    addTopicPrerequisite("storm watch", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"started"
        ])
    ]));
    addTopic("salt spray", "@D@From the roof walk you inspect the "
        "skylight. A crack runs through the pane; salt crystals cling "
        "to the inner frame above the figurehead. @S@'There it is,' "
        "Grubb says. 'No ghost, just a bad seal and a hard wind.'");
    addTopicEvent("salt spray", "inspectSkylight");
    addTopicPrerequisite("salt spray", ([
        "local assignment":([
            "type":"quest state",
            "state key":questStateKey,
            "value":"storm watched"
        ])
    ]));
    addResponse("first conversation", "What happens to the figurehead?",
        "@D@You ask about the painted face in the harbor gallery.");
    addResponseTopic("first conversation",
        "What happens to the figurehead?", "weeping figurehead");
    addResponse("weeping figurehead", "I will watch through a storm.",
        "@D@You agree to keep a careful watch.");
    addResponseTopic("weeping figurehead", "I will watch through a storm.",
        "storm watch");
    addResponse("storm watch", "I will inspect the roof walk.",
        "@D@You climb the ladder to the museum roof walk.");
    addResponseTopic("storm watch", "I will inspect the roof walk.",
        "salt spray");
}
