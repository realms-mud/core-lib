//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'A knight is a promise that walks "
        "around. Try not to trip.'");
    addTopic("the chapter", "@S@'We keep a small chapter here. Messengers "
        "come through more often than recruits, but the roll remains "
        "open to anyone who can keep an oath.'");
    addResponse("first conversation", "What does the chapter do?",
        "@S@'We keep the road's obligations in view and teach the "
        "young to listen before they swing.'");
    addResponseTopic("first conversation", "What does the chapter do?",
        "the chapter");
}
