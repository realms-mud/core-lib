//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'State your business. If it is "
        "the cart road, the toll is posted. Keep to the road unless "
        "someone at the works gives you leave.'");
    addTopic("the toll", "@S@'Vargath holds the crown concession. "
        "Loaded carts pay for the road; walkers do not. That is what "
        "the board says, and I am not paid to argue with it.'");
    addTopic("Skarrow", "@D@Pike glances toward the outpost. "
        "@S@'Captain Skarrow keeps the count. If he asks about a "
        "missing worker, I heard nothing.'");
    addTopic("the families", "@S@'They say the families in the hamlet "
        "are here for their own safety. No one asks them.'");

    addResponse("first conversation", "What is the toll for?",
        "@D@You ask about the posted charge.");
    addResponseTopic("first conversation", "What is the toll for?",
        "the toll");
    addResponse("first conversation", "Who keeps the count?",
        "@D@You ask about the workers.");
    addResponseTopic("first conversation", "Who keeps the count?",
        "Skarrow");
    addResponse("first conversation", "Why are the families here?",
        "@D@You ask about the hamlet below the post.");
    addResponseTopic("first conversation",
        "Why are the families here?", "the families");
}
