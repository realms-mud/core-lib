//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'We were boys with a grudge "
        "and a fool for a leader. Three men died. I count them "
        "every night.'");
    addTopic("the three names", "@D@Brannoc pauses, then says the names "
        "aloud. @S@'Heddan. Lendral. Androvar. I remember them. I "
        "have not yet decided whether I can stand before Hanna's cairn.'");
    addTopicEvent("the three names", "recordBrannocResponse");
    addTopicPrerequisite("the three names", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"testimony heard"
        ])
    ]));
    addTopic("Brannoc agrees to face Hanna", "@D@Brannoc looks toward "
        "the coast road. @S@'I will go to the cairn. I will say their "
        "names where she can hear me.'");
    addTopicEvent("Brannoc agrees to face Hanna", "brannocAgreesToCairn");
    addTopicPrerequisite("Brannoc agrees to face Hanna", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"brannoc responded"
        ])
    ]));
    addTopic("Brannoc refuses and leaves", "@D@Brannoc turns away "
        "from the fire. @S@'I cannot face Hanna. I will leave Linwaeth.'");
    addTopicEvent("Brannoc refuses and leaves",
        "brannocLeavesLinwaeth");
    addTopicPrerequisite("Brannoc refuses and leaves", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"brannoc responded"
        ])
    ]));
    addTopic("winter count", "@S@'Count the blankets, the coughs, and "
        "the hands willing to work. A bed is not a gift if we earn it.'");
    addTopic("winter in shed", "@D@You ask Brannoc to let the camp "
        "winter in the old shed and take gate work in return.");
    addTopicEvent("winter in shed", "winterInShed");
    addTopic("move to coast", "@D@You ask Brannoc to move the camp "
        "toward the coast road.");
    addTopicEvent("move to coast", "moveToCoastRoad");
    addTopic("expose crates", "@D@You show Brannoc the cart-yard marks "
        "on the crates in the old shed.");
    addTopicEvent("expose crates", "exposeKellCrates");
    addResponse("first conversation", "May I bring you my count?",
        "@S@'Bring the facts, not a speech. Then I will answer you.'");
    addResponseTopic("first conversation", "May I bring you my count?",
        "winter count");
    addResponse("first conversation",
        "Jory told me what he saw. Can you speak their names?",
        "@D@You ask Brannoc to name the three dead.");
    addResponsePrerequisite("first conversation",
        "Jory told me what he saw. Can you speak their names?",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"testimony heard"
            ])
        ]));
    addResponseTopic("first conversation",
        "Jory told me what he saw. Can you speak their names?",
        "the three names");
    addResponse("first conversation",
        "Will you come to the cairn and speak with Hanna?",
        "@D@You ask Brannoc to face Hanna at the cairn.");
    addResponsePrerequisite("first conversation",
        "Will you come to the cairn and speak with Hanna?",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"brannoc responded"
            ])
        ]));
    addResponseTopic("first conversation",
        "Will you come to the cairn and speak with Hanna?",
        "Brannoc agrees to face Hanna");
    addResponse("first conversation",
        "I will not press you if you cannot face her.",
        "@D@You leave the decision with Brannoc.");
    addResponsePrerequisite("first conversation",
        "I will not press you if you cannot face her.",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"brannoc responded"
            ])
        ]));
    addResponseTopic("first conversation",
        "I will not press you if you cannot face her.",
        "Brannoc refuses and leaves");
}
