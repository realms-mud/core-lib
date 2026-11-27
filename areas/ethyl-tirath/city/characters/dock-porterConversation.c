//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Halwen pats the nearest "
        "barrel to check its lashings. @S@'Mind the rope, please. "
        "A wet coil can take your feet out from under you.'");
    addTopic("docks", "@S@'The outer pier is for quick unloading. "
        "The harbor office marks the berths, and we take anything "
        "fragile by hand instead of trusting a jolting cart.'");
    addTopic("camp", "@S@'The Aegis camp is just east of the quay. "
        "Their supply carts come through early, before the market "
        "road gets busy.'");
    addTopic("work", "@S@'A porter checks the weight, the knot, and "
        "the chalk mark. If one is wrong, the crate waits until the "
        "office can settle it.'");
    addResponse("first conversation", "Where do the ships unload?",
        "@D@He nods toward the working pier.");
    addResponseTopic("first conversation", "Where do the ships unload?",
        "docks");
    addResponse("first conversation", "Is the camp far from here?",
        "@D@He points along the short eastern track.");
    addResponseTopic("first conversation", "Is the camp far from here?",
        "camp");
    addResponse("first conversation", "What is the chalk for?",
        "@D@Halwen shows the neat mark on a crate.");
    addResponseTopic("first conversation", "What is the chalk for?",
        "work");
}
