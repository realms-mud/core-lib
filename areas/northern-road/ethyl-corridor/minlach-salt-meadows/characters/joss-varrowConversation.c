//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'I have a gun-punt, a bad back, "
        "and a fox to see to.'");
    addTopic("torn nets", "@D@Joss rubs a broken knot between his "
        "thumb and forefinger. @S@'Something takes fish from the racks. "
        "It leaves the nets in a worse state than it found them.'");
    addResponse("first conversation", "What damaged your nets?",
        "@D@You ask about the torn line.");
    addResponseTopic("first conversation", "What damaged your nets?",
        "torn nets");
}
