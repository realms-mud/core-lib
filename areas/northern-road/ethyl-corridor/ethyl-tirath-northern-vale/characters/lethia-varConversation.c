//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Lethia sets the twine aside "
        "and nods toward the road. @S@'The vale farms are small and "
        "spread out. We share the spring and keep the drains clear; "
        "the road brings the millers and seed merchants through.'");
    addTopic("the harvest", "@S@'Most families cut their own grain. "
        "When a field is ready, neighbors lend hands and take their "
        "turn at the threshing floor.'");
    addTopic("the stream bridge", "@S@'The stone bridge is for the "
        "road and anyone on foot. It holds well, but carts cross "
        "one at a time when the water is high.'");
    addTopic("the spring", "@S@'The spring is common water. Please "
        "leave the trough clean and set the bucket back on its hook.'");
    addResponse("first conversation", "What grows here?",
        "@D@Lethia nods toward the fields beyond the houses.");
    addResponseTopic("first conversation", "What grows here?",
        "the harvest");
    addResponse("first conversation", "How do I cross the stream?",
        "@D@She points to the road bridge.");
    addResponseTopic("first conversation", "How do I cross the stream?",
        "the stream bridge");
    addResponse("first conversation", "May I drink from the spring?",
        "@D@Lethia gestures toward the common trough.");
    addResponseTopic("first conversation", "May I drink from the spring?",
        "the spring");
}
