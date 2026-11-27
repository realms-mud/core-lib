//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Jem compares a split tally tag "
        "with the wool-market ledger. @S@'The scale doesn't care who you "
        "are. I'm trying to be more like the scale.'");
    addTopic("the Llenadur record", "@S@'This ledger lists Hadrath-tallied "
        "cattle as sold here, but the road tally has no matching departure. "
        "It is a discrepancy to check, not proof against any drover.'");
    addTopicEvent("the Llenadur record", "recordLlenadurEvidence");
    addResponse("first conversation", "What does the market ledger show?",
        "@D@You ask Jem to compare the wool record with the split tally.");
    addResponseTopic("first conversation",
        "What does the market ledger show?", "the Llenadur record");
}
