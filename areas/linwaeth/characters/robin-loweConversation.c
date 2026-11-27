//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'It's good money. I don't ask "
        "why it's good.'");
    addTopic("the route", "@S@'My mother lives north of here. I send "
        "my wages home and try not to wonder why the runs pay so well.'");
    addResponse("first conversation", "Where do the carts go?",
        "@S@'North to the marsh landing, south to the coast. I load "
        "what I am told and keep the wheels moving.'");
    addResponseTopic("first conversation", "Where do the carts go?",
        "the route");
}
