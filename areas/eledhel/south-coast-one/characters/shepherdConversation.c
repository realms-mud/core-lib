//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'The drove road is kept clear "
        "for the flocks. Keep to it after dark; the western track is "
        "rough country.'");
    addTopic("Lowenna", "@S@'My daughter keeps the old earth-house "
        "below the holding. She presses ewe's-milk cheese there; take "
        "the stair down if you would speak with her.'");
    addResponse("first conversation", "Where can I find Lowenna?",
        "@D@Tiriel points to the low stair beside the holding.");
    addResponseTopic("first conversation", "Where can I find Lowenna?",
        "Lowenna");
}
