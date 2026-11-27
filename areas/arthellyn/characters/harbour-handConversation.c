//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Eryn lays the coil beside a "
        "small rowboat. @S@'This berth is for the local craft. We keep "
        "the entrance clear and do not crowd the pier with deep-water "
        "ships.'");
    addTopic("the bay", "@S@'The inner bay is sheltered once you are "
        "through the passage. The Mouth is different water: cross-currents, "
        "hidden granite, and surf from the open sea.'");
    addTopic("the boats", "@D@She checks a knot before answering. "
        "@S@'Skiffs and other small boats can use this cove. There is "
        "no room here for a battleship, and no reason to force one in.'");
    addResponse("first conversation", "Can I take a boat out?",
        "@S@'Ask the crew before you untie anything. We check the "
        "tide and flags; a calm berth does not mean the Mouth is safe.'");
    addResponseTopic("first conversation", "Can I take a boat out?",
        "the bay");
    addResponse("first conversation", "What is beyond the harbour?",
        "@S@'The outer face takes the open surf. From here the Mouth "
        "looks wider than it is, and the current makes a liar of the "
        "surface.'");
    addResponseTopic("first conversation", "What is beyond the harbour?",
        "the bay");
    addResponse("the boats", "Can a large ship enter?",
        "@D@Eryn glances at the narrow granite passage. "
        "@S@'Not a battle ship. The harbour is built for light craft.'");
}
