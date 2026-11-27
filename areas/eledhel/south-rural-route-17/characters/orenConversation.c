//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Oren wipes chalk from his "
        "fingers and checks the fence line. @S@'Mireth and I share "
        "a trough, so we share a stray ewe now and then.'");
    addTopic("wool tally", "@D@He turns the slate to the corrected "
        "column. @S@'That mark is the same ewe, not a missing fleece. "
        "Mireth counted it at the fold and I counted it at the trough. "
        "No one owes a bale or a coin.'");
    addResponse("first conversation", "What is the slate for?",
        "@S@'A fair count before the wool leaves the commons. "
        "Someone found the corrected slate on the road.'");
    addResponseTopic("first conversation", "What is the slate for?",
        "wool tally");
    addResponse("wool tally", "Should I tell Mireth?",
        "@S@'Please. She is family, and she should hear the count "
        "from me before a rumor reaches the market.'");
}
