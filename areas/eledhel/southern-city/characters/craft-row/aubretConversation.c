//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Aubret holds a glass vessel up "
        "to the window. @S@'A flaw shows when the light catches it.'");
    addTopic("glass orders", "@S@'Mellen handles the straw and crate. "
        "I am responsible for a clean edge and even walls.'");
    addResponse("first conversation", "How do you check each piece?",
        "@D@Aubret turns the vessel slowly in the light.");
    addResponseTopic("first conversation",
        "How do you check each piece?", "glass orders");
}
