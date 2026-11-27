//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Rees pulls a bitten apple "
        "from the grass. @S@'The horses get the windfalls before the cider "
        "does. Every year.'");
    addTopic("the supper", "@S@'At the Riders' Supper the riders eat "
        "first. I want the orchard to provide a decent cup for them.'");
    addResponse("first conversation", "What is wrong with the orchard?",
        "@S@'Wasps, loose horses, and Gwion saying the fence is my fault.'");
    addResponseTopic("first conversation",
        "What is wrong with the orchard?", "the supper");
}
