//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Tam counts the rivets once more. "
        "@S@'I've counted every rivet. Twice. There's one more than "
        "the ledger.'");
    addTopic("the work", "@S@'I count fittings and write down what "
        "Corven tells me. One day he might let me check a pin myself.'");
    addResponse("first conversation", "What are you learning?",
        "@D@You ask what Corven has him doing at the bench.");
    addResponseTopic("first conversation", "What are you learning?",
        "the work");
}
