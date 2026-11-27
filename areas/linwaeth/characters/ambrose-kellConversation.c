//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Everyone needs a cart. I just "
        "make sure there is always one.'");
    addTopic("cart routes", "@S@'We run north to Rhuendhen and south "
        "toward Caddow Inlet. The tide can stop a cart as surely as "
        "a broken axle.'");
    addResponse("first conversation", "Can you carry a load south?",
        "@S@'If the load is lawful and the road passable, certainly.'");
    addResponseTopic("first conversation", "Can you carry a load south?",
        "cart routes");
}
