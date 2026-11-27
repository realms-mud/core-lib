//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I've stolen bread, buttons, "
        "and a goose. Who steals a ship's bell?'");
    addTopic("the old shed", "@S@'There are crates behind the straw. "
        "Their marks match the carts that come after dark.'");
    addTopic("the wall drain", "@S@'There's a low drain beneath the "
        "south wall. I can get to market without using the gate.'");
    addResponse("first conversation", "Why do you watch the old shed?",
        "@S@'Because crates do not grow there, and someone keeps "
        "bringing them.'");
    addResponseTopic("first conversation",
        "Why do you watch the old shed?", "the old shed");
}
