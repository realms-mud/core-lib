//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Lord Tirian turns from the sea. "
        "@S@'Welcome to Arthellyn. Our lands are small, but their "
        "position is as useful now as our fathers intended.'");
    addTopic("the holding", "@S@'An ancestor chose this hard, rocky "
        "ground nearly two thousand years ago, rather than the easier "
        "farmland below. It has served the house well.'");
    addTopic("the northern bulwark", "@S@'Arthellyn has long been a "
        "northern bulwark against the orcs. We keep the high passes "
        "watched and the southern approach ready for those who need it.'");
    addTopic("the Mouth", "@D@He looks out toward the granite pillars. "
        "@S@'The Mouth guards the bay. Its cross-currents are hard to "
        "read, and the broken stone below the surface leaves little "
        "room for error.'");
    addTopic("the family", "@S@'I am Halgaladh and Arwaniel's "
        "grandfather. Their family has held this coast through many "
        "changes in the kingdom.'");
    addResponse("first conversation", "Why was Arthellyn built here?",
        "@S@'An ancestor chose the high, rocky ground nearly two "
        "thousand years ago. Its position matters more than the easier "
        "land below.'");
    addResponseTopic("first conversation",
        "Why was Arthellyn built here?", "the holding");
    addResponse("first conversation", "What is Arthellyn's purpose?",
        "@S@'We are the northern bulwark against the orcs. The passes "
        "and the southern approach must both remain watched.'");
    addResponseTopic("first conversation",
        "What is Arthellyn's purpose?", "the northern bulwark");
    addResponse("first conversation", "Is the bay safe to sail?",
        "@S@'Inside the harbour, small craft find shelter. Through the "
        "Mouth, the currents and hidden granite demand a careful crew.'");
    addResponseTopic("first conversation",
        "Is the bay safe to sail?", "the Mouth");
}
