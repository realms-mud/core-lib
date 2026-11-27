//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Elen checks a white boundary "
        "marker and offers a folded road map. @S@'The gate road is "
        "clear. I can point you toward the city or a safe rest stop.'");
    addTopic("the gate", "@S@'Follow the white markers north. The "
        "cobble begins after the last rise and leads straight to the "
        "south gate.'");
    addTopic("the false lane", "@S@'The west track ends at a private "
        "orchard wall. The warning board is accurate; stay on the "
        "public gravel road.'");
    addResponse("first conversation", "How do I reach Arthellyn?",
        "@D@Elen points to the northbound road. "
        "@S@'Keep the white stones on your right and you will reach "
        "the south gate.'");
    addResponseTopic("first conversation", "How do I reach Arthellyn?",
        "the gate");
    addResponse("first conversation", "Can I rest nearby?",
        "@D@She gestures toward the orchard shelter. "
        "@S@'The rest yard is open, with water and a lantern.'");
}
