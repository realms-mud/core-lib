//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Lady Ysmay closes her book and "
        "welcomes you with an affectionate smile. @S@'There you are, "
        "love. I was beginning to think the west road had stolen all "
        "your free hours.'");
    addTopic("stone custom", "@D@She turns the smooth stone between her "
        "fingers. @S@'Your grandmother left a pebble at the standing "
        "stones before every journey. I keep the custom because it "
        "reminds me to send you safely on your way.'");
    addResponse("first conversation", "What is that stone for?",
        "@D@You ask about the smooth pebble beside her book.");
    addResponseTopic("first conversation", "What is that stone for?",
        "stone custom");
    addResponse("stone custom", "I will remember the custom.",
        "@D@She places the pebble in your palm, then closes your fingers "
        "over it. @S@'Remember me when you leave it.'");
}
