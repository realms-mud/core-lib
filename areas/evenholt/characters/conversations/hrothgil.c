//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Hrothgil tests a girth strap "
        "with two fingers. @S@'A horse will forgive a long road sooner "
        "than a careless buckle.'");
    addTopic("the stable", "@S@'Cyril keeps the feed list. I keep the "
        "animals calm and the tack dry. If the camp is full, we turn "
        "away riders before we overwork a horse.'");
    addTopic("the hill horses", "@D@He glances toward the ridge. "
        "@S@'A steep descent is easy until a rider stops watching the "
        "ground. Walk the last pitch and both of you get home.'");
    addResponse("first conversation", "How is the stable run?",
        "@D@You ask about his early morning checks.");
    addResponseTopic("first conversation", "How is the stable run?",
        "the stable");
    addResponse("first conversation", "Can I ride down the ridge?",
        "@D@You ask about the narrow slope.");
    addResponseTopic("first conversation", "Can I ride down the ridge?",
        "the hill horses");
}
