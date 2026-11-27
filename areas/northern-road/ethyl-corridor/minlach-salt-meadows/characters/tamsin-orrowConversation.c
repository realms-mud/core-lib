//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'I carry small goods and "
        "smaller promises. Both need protecting from the rain.'");
    addTopic("letters north", "@D@Tamsin taps the waxed packet. "
        "@S@'Wenna has a letter for Corrin. I will take it north, "
        "but I could use another pair of careful hands.'");
    addTopic("corridor reports", "@S@'The marsh road is firm only at "
        "the right tide. The hill hostel has a good roof and a bad "
        "singing rule.'");
    addResponse("first conversation", "Do you carry messages?",
        "@D@You ask about the sealed packet.");
    addResponseTopic("first conversation", "Do you carry messages?",
        "letters north");
    addResponse("first conversation", "What is the road like?",
        "@D@You ask about the route ahead.");
    addResponseTopic("first conversation", "What is the road like?",
        "corridor reports");
}
