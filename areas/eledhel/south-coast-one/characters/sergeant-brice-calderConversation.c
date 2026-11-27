//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Every trip I add a stone. "
        "Someday it'll be tall enough to see from Linwaeth.'");
    addTopic("Brannoc at the cairn", "@D@You tell Calder that Brannoc "
        "has come to speak with Hanna. @S@'I can let them speak, or "
        "I can arrest him for the ambush. The choice is yours.'");
    addTopicPrerequisite("Brannoc at the cairn", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"brannoc agreed"
        ])
    ]));
    addTopic("Calder stands aside", "@D@You ask Calder not to interfere. "
        "@S@'I will let Hanna speak. I will add a stone, then step away.'");
    addTopicEvent("Calder stands aside", "calderStandsAside");
    addTopicPrerequisite("Calder stands aside", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"brannoc agreed"
        ])
    ]));
    addTopic("Calder arrests Brannoc", "@D@You ask Calder to arrest "
        "Brannoc. @S@'The law is clear. He will answer for the ambush.'");
    addTopicEvent("Calder arrests Brannoc", "calderArrestsBrannoc");
    addTopicPrerequisite("Calder arrests Brannoc", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"brannoc agreed"
        ])
    ]));
    addResponse("first conversation",
        "Brannoc has come to the cairn.",
        "@D@You tell Calder that Brannoc has come to speak with Hanna.");
    addResponsePrerequisite("first conversation",
        "Brannoc has come to the cairn.",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"brannoc agreed"
            ])
        ]));
    addResponseTopic("first conversation",
        "Brannoc has come to the cairn.", "Brannoc at the cairn");
    addResponse("Brannoc at the cairn",
        "Please stand aside and let Hanna speak.",
        "@D@You ask Calder to let Hanna speak with Brannoc.");
    addResponsePrerequisite("Brannoc at the cairn",
        "Please stand aside and let Hanna speak.",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"brannoc agreed"
            ])
        ]));
    addResponseTopic("Brannoc at the cairn",
        "Please stand aside and let Hanna speak.", "Calder stands aside");
    addResponse("Brannoc at the cairn",
        "Do your duty and arrest Brannoc.",
        "@D@You ask Calder to arrest Brannoc for the ambush.");
    addResponsePrerequisite("Brannoc at the cairn",
        "Do your duty and arrest Brannoc.",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"brannoc agreed"
            ])
        ]));
    addResponseTopic("Brannoc at the cairn",
        "Do your duty and arrest Brannoc.", "Calder arrests Brannoc");
}
