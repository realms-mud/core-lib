//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Talia folds the shirt and "
        "sets it near the cradle. @S@'Come in, if you need directions. "
        "The upper lane is busy only when the harbor carts are late.'");
    addTopic("home", "@S@'We keep the windows open when the wind is "
        "mild. It carries the salt smell up the hill, though the house "
        "stays quiet once the market closes.'");
    addTopic("family", "@S@'The little one has decided every ship "
        "belongs to us. The drawing on the slate is a fleet now, "
        "apparently.'");
    addTopic("directions", "@S@'The market is downhill and south. "
        "The Magistrate's hall is by the sundial square; the gate road "
        "runs straight down from there.'");
    addResponse("first conversation", "Do you have a family here?",
        "@D@She glances at the cradle by the window.");
    addResponseTopic("first conversation", "Do you have a family here?",
        "family");
    addResponse("first conversation", "What is it like living here?",
        "@D@She looks toward the open window.");
    addResponseTopic("first conversation",
        "What is it like living here?", "home");
    addResponse("first conversation", "How do I find the market?",
        "@D@She points down the lane.");
    addResponseTopic("first conversation", "How do I find the market?",
        "directions");
}
