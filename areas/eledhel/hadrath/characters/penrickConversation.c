//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Penrick wipes rust-red mud "
        "from his hands. @S@'The stream bleeds iron. I just catch it.'");
    addTopic("the pit", "@S@'The water is rising again. If I can drain "
        "the lower cut, Johan in Linwaeth will take the next load.'");
    addResponse("first conversation", "What is bog iron used for?",
        "@S@'Good tools, if it is dried and worked right. Ask Johan.'");
    addResponseTopic("first conversation",
        "What is bog iron used for?", "the pit");
}
