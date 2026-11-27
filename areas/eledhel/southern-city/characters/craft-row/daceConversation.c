//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Dace studies a boat-frame "
        "pattern beside the saw pit. @S@'A frame has to fit the hull.'");
    addTopic("boat frames", "@S@'Edril brings the hull measurements. "
        "I cut the timbers to fit, not the other way around.'");
    addResponse("first conversation", "What do you build here?",
        "@D@Dace points to the measured timbers.");
    addResponseTopic("first conversation", "What do you build here?",
        "boat frames");
}
