//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Knights fight. I feed them. "
        "Guess which is harder.'");
    addTopic("the stores", "@S@'A chapter runs on oats, clean linen, "
        "and people who remember to put the kettle back.'");
    addResponse("first conversation", "Do the squires eat well?",
        "@S@'They eat enough. Their mothers still write to ask.'");
    addResponseTopic("first conversation", "Do the squires eat well?",
        "the stores");
}
