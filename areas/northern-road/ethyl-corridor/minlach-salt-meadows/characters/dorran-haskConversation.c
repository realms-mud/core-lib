//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'Fish do not pay tolls. Nor do "
        "I on the nights I am a fish.'");
    addTopic("night boats", "@D@Dorran looks toward the dike. "
        "@S@'A boat leaves when the tide says so. A cart leaves when "
        "someone wants it not seen.'");
    addResponse("first conversation", "Where do your boats go at night?",
        "@D@You ask about the covered boats.");
    addResponseTopic("first conversation",
        "Where do your boats go at night?", "night boats");
}
