//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Miri guards the driftwood post "
        "with both hands. @S@'It is an elephant. You have to stand where "
        "the current bends. Grandad never stands in the right place.'");
    addTopic("the picture", "@S@'Iver let me keep this page. The picture "
        "has a trunk, and the rock has one too, if you look from here. "
        "The book is in the manor library.'");
    addTopic("the tally", "@S@'I mark every stone that skips twice. "
        "Grandad says the river does not care about my marks. That is "
        "why I have to keep them.'");

    addResponse("first conversation", "What does the picture show?",
        "@D@You ask about the torn page.");
    addResponseTopic("first conversation", "What does the picture show?",
        "the picture");
    addResponse("first conversation", "What are the notches for?",
        "@D@You point to the marks in the post.");
    addResponseTopic("first conversation", "What are the notches for?",
        "the tally");
}
