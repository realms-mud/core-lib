//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I keep these stones for my "
        "brother. I want his name spoken, not a hand cut off in payment.'");
    addTopic("the cairn", "@S@'Heddan, Lendral, and Androvar. The Aegis "
        "escorts add a stone when their road brings them here.'");
    addTopic("the book", "@S@'My brother loved this old book. I keep it "
        "dry here, and read it when the wind is too loud.'");
    addTopic("speak with Jory", "@D@You agree to hear Jory Keast's "
        "memory before speaking with Brannoc. @S@'He works at the "
        "kelp pits east along the shore lane. Let him tell you what "
        "he remembers.'");
    addTopicEvent("speak with Jory", "beginSayHisName");
    addTopic("Brannoc adds a stone", "@D@Brannoc speaks the three names "
        "and sets a stone beside the others. @S@'He did not turn away. "
        "That is enough for today.'");
    addTopicEvent("Brannoc adds a stone", "recordHannaPeace");
    addTopicPrerequisite("Brannoc adds a stone", ([
        "local assignment":([
            "type":"quest state",
            "state key":
                "/areas/eledhel/south-coast-one/quests/say-his-name.c",
            "value":"calder stood aside"
        ])
    ]));
    addRepeatableTopic("leave a stone",
        "@D@You place a stone at the cairn. @S@'A name remembered is "
        "not an apology, but it should not be forgotten.'");
    addResponse("first conversation", "I will ask Jory what he remembers.",
        "@D@You offer to hear Jory's account before going to Linwaeth.");
    addResponseTopic("first conversation",
        "I will ask Jory what he remembers.", "speak with Jory");
    addResponse("first conversation", "Brannoc came to the cairn.",
        "@D@You tell Hanna that Brannoc has come to speak with her.");
    addResponsePrerequisite("first conversation",
        "Brannoc came to the cairn.",
        ([
            "local assignment":([
                "type":"quest state",
                "state key":
                    "/areas/eledhel/south-coast-one/quests/"
                    "say-his-name.c",
                "value":"calder stood aside"
            ])
        ]));
    addResponseTopic("first conversation", "Brannoc came to the cairn.",
        "Brannoc adds a stone");
    addResponse("first conversation", "What do you want from the man "
        "who led them?",
        "@S@'I want him to say my brother's name, and the names of the "
        "others. Nothing can make that night right.'");
    addResponseTopic("first conversation",
        "What do you want from the man who led them?", "the cairn");
    addResponse("the cairn", "May I leave a stone?",
        "@S@'You may. Remember the names as you place it.'");
    addResponseTopic("the cairn", "May I leave a stone?", "leave a stone");
}
