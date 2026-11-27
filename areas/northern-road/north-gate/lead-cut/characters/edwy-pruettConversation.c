//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Edwy watches the water line on "
        "the stones. @S@'It was on a roof. Roofs are very careless with "
        "it.'");
    addTopic("lead evidence", "@D@You show Edwy the lead from his cache. "
        "@S@'All right. I took it down, and I can put it right with the "
        "guard or give you the name of the man who buys it.'");
    addTopic("turned in", "@D@You take Edwy and the evidence to the "
        "gate guard. He goes without a struggle.");
    addTopicEvent("turned in", "turnEdwyIn");
    addTopic("buyer named", "@D@Edwy gives you the name before slipping "
        "away. @S@'Ianto Wick, up at Gundil. He buys net-weights.'");
    addTopicEvent("buyer named", "tradeForIanto");

    addResponse("first conversation", "I found your roof-lead cache.",
        "@D@You lay out the evidence from the dry vault.");
    addResponseTopic("first conversation",
        "I found your roof-lead cache.", "lead evidence");
    addResponse("lead evidence", "Take Edwy to the gate guard.",
        "@D@You tell Edwy that you will report him and his cache.");
    addResponsePrerequisite("lead evidence",
        "Take Edwy to the gate guard.", ([
            "lead on roofs":([
                "type":"quest state",
                "state key":"/areas/northern-road/north-gate/lead-cut/"
                    "quests/lead-on-the-roofs.c",
                "value":"cache found"
            ])
        ]));
    addResponseTopic("lead evidence", "Take Edwy to the gate guard.",
        "turned in");
    addResponse("lead evidence", "Let him go for his buyer's name.",
        "@D@You offer Edwy a clean escape in exchange for his buyer.");
    addResponsePrerequisite("lead evidence",
        "Let him go for his buyer's name.", ([
            "lead on roofs":([
                "type":"quest state",
                "state key":"/areas/northern-road/north-gate/lead-cut/"
                    "quests/lead-on-the-roofs.c",
                "value":"cache found"
            ])
        ]));
    addResponseTopic("lead evidence",
        "Let him go for his buyer's name.", "buyer named");
}
