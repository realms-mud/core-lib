//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I drive. I don't load, I don't "
        "count, I don't ask.'");
    addTopic("the loads", "@S@'Some loads are marked for Anor, some for "
        "Rhuendhen. I am starting to notice how little I know about them.'");
    addResponse("first conversation", "Are you bound for the coast?",
        "@S@'When the yard gives me a south run, yes. It is a long road.'");
    addResponseTopic("first conversation", "Are you bound for the coast?",
        "the loads");
}
