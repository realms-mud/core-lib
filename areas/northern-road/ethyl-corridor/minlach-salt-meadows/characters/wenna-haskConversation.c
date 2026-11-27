//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'Salt keeps everything but a "
        "promise. Corrin used to write every market day.'");
    addTopic("first boil", "@D@Wenna points to the white crust on the "
        "doorstep. @S@'First Boil is for luck. The tally is for the "
        "crown, and those are not the same measure.'");
    addTopic("corrin", "@S@'If you meet him north, tell Corrin his "
        "mother still keeps his place at the table.'");
    addResponse("first conversation", "What is the First Boil?",
        "@D@You ask about the salt on the threshold.");
    addResponseTopic("first conversation", "What is the First Boil?",
        "first boil");
    addResponse("first conversation", "Do you have family in the north?",
        "@D@You ask whether anyone is waiting for news.");
    addResponseTopic("first conversation",
        "Do you have family in the north?", "corrin");
}
