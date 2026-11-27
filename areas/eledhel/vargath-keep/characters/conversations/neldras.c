//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Neldras checks a ledger, then "
        "closes it. @S@'I keep the shift list. If you are looking for "
        "work, speak to the foreman on duty.'");
    addTopic("the books", "@S@'The public books show lawful sales. "
        "There is a separate page for southern accounts, but the cipher "
        "is not mine to explain.'");
    addTopic("Vargath", "@D@His expression tightens. @S@'He is my "
        "brother. We do not agree on what a mine owes the people who "
        "work it.'");
    addTopic("the workers", "@S@'A shift ends when the count is right "
        "and the lamps are out. I keep names here because a number "
        "does not come home to a family.'");
    addResponse("first conversation", "What do the books record?",
        "@D@You ask about the ledger.");
    addResponseTopic("first conversation", "What do the books record?",
        "the books");
    addResponse("first conversation", "Are you related to Vargath?",
        "@D@You ask about their shared name.");
    addResponseTopic("first conversation", "Are you related to Vargath?",
        "Vargath");
    addResponse("first conversation", "How are the workers treated?",
        "@D@You ask about the miners.");
    addResponseTopic("first conversation",
        "How are the workers treated?", "the workers");
}
