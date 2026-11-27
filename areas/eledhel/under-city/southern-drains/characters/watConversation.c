//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Wat crouches on the raised shelf, "
        "watching the water below. @S@'I ran when Kell came looking. "
        "I know these public drains, but I need help getting out.'");
    addTopic("wat's account", "@S@'I carried messages, not knives. "
        "I'll tell you the safe public route out, but I won't lead "
        "anyone to a hidden way.'");
    addTopicEvent("wat's account", "findWat");
    addResponse("first conversation", "Tell me why you are hiding.",
        "@D@Wat looks toward the outfall and then back to the west.");
    addResponseTopic("first conversation",
        "Tell me why you are hiding.", "wat's account");
}
