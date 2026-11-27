//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Arwaniel sets the sounding line "
        "across her palm. @S@'The inner harbour is shelter. The Mouth "
        "is a different question.'");
    addTopic("the Ellivar", "@S@'The Ellivar is a good little ship, "
        "and she deserves a captain who knows when not to sail.'");
    addTopic("the Mouth", "@S@'Granite hides under the current there. "
        "Read the foam, take the soundings, and do not let pride set "
        "your course.'");
    addResponse("first conversation", "What do you sail?",
        "@D@You ask about the ship beside the quay.");
    addResponseTopic("first conversation", "What do you sail?",
        "the Ellivar");
    addResponse("first conversation", "Can I cross the Mouth?",
        "@D@You ask about the channel beyond the sheltered harbour.");
    addResponseTopic("first conversation", "Can I cross the Mouth?",
        "the Mouth");
}
