//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Old Cobb wipes clay from the "
        "wheel. @S@'A good pot stands level before it ever meets the fire.'");
    addTopic("pottery", "@S@'Faren has a steady hand. The wheel teaches "
        "patience before it teaches speed.'");
    addResponse("first conversation", "What makes a pot well made?",
        "@D@Old Cobb taps the rim of a finished bowl.");
    addResponseTopic("first conversation", "What makes a pot well made?",
        "pottery");
}
