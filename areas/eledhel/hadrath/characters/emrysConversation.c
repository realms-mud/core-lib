//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/hadrath/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Emrys turns a page toward "
        "the light. @S@'Ink doesn't lie. People hold the pen.'");
    addTopic("the record room", "@S@'The keep's account lists the "
        "same herd twice. I need the split sticks before I name anyone.'");
    addTopicEvent("the record room", "compareKeepLedger");
    addResponse("first conversation", "What do you need?",
        "@S@'Compare the road count with the book. Bring me the "
        "other half of the tally.'");
    addResponseTopic("first conversation", "What do you need?",
        "the record room");
}
