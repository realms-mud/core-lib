//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Jorren checks a line against "
        "its source before lifting his pen. @S@'A copy should show "
        "where the page is damaged.'");
    addTopic("copying service", "@S@'I copy letters and public records. "
        "If the original is unclear, I mark the gap rather than fill it.'");
    addResponse("first conversation", "Can you copy a letter?",
        "@D@Jorren clears a place beside the blotter.");
    addResponseTopic("first conversation", "Can you copy a letter?",
        "copying service");
}
