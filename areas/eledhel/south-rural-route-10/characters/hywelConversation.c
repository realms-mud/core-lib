//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Hywel checks the cuts on a pair "
        "of tally sticks. @S@'Every beast on this road is a number, and "
        "every number is somebody's winter.'");
    addTopic("the split tally", "@S@'The Count House stick and its mate "
        "show a Llenadur sale, but the road count has a second entry for "
        "the same herd. The marks show a mismatch, not who made it.'");
    addTopicEvent("the split tally", "recordCountHouseEvidence");
    addResponse("first conversation", "Do the split sticks agree?",
        "@D@You ask Hywel to compare the road tally with the Count House "
        "record.");
    addResponseTopic("first conversation", "Do the split sticks agree?",
        "the split tally");
}
