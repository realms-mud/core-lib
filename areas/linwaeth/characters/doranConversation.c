//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/linwaeth/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Watch the casks on the left. "
        "The old stonework under the east wall is older than this inn.'");
    addTopic("old cellar", "@S@'That floor was laid over a low cellar. "
        "The beam has kept the hatch shut since before I started brewing. "
        "With it braced, I can lift the boards.'");
    addTopicEvent("old cellar", "openOldCellar");
    addTopic("child's knife", "@S@'There it is, under the cracked tile. "
        "Those initials are young Inaeus and the boys from his old feud.'");
    addTopicEvent("child's knife", "findChildKnife");
    addResponse("first conversation", "What is under the floor?",
        "@S@'A cellar hatch, sealed under the old beam. Ask Johan to "
        "brace it before I try to move anything.'");
    addResponseTopic("first conversation", "What is under the floor?",
        "old cellar");
    addResponse("old cellar", "I will look for the keepsake.",
        "@D@You step into the cellar and search the cracked tiles.");
    addResponseTopic("old cellar", "I will look for the keepsake.",
        "child's knife");
}
