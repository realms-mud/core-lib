//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'They're clever on grass and "
        "stupid on water, same as most men.'");
    addTopic("flood flock", "@D@Bethan points to the far creek folds. "
        "@S@'The spring tide can cut off three ewes before a person "
        "has time to curse.'");
    addResponse("first conversation", "Are the sheep in danger?",
        "@D@You ask about the far pasture.");
    addResponseTopic("first conversation", "Are the sheep in danger?",
        "flood flock");
}
