//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Belven taps the moss from a "
        "boundary stone and nods toward the mill race. @S@'I keep the "
        "roadside drains open. Adereth keeps the waterwheel turning; "
        "we trade complaints whenever leaves plug the same channel.'");
    addTopic("the stone", "@S@'Those shallow marks are old flood levels, "
        "not a boundary dispute. The bright scrape is Adereth's check "
        "after another tally washed loose. The water never reached the "
        "road, so look to the broken strap at the bridge.'");
    addTopic("the woods", "@S@'The hazel and beech are worked in small "
        "lots. Fallen nuts are fair forage; take an axe to a standing "
        "tree and you owe the village a new one.'");
    addTopic("the mill", "@S@'Adereth is my neighbor. When her sacks go "
        "missing, I check the ditch and bridge before I blame a cart.'");
    addResponse("first conversation", "What do the marks mean?",
        "@S@'The lowest cut shows the flood line from last spring.'");
    addResponseTopic("first conversation", "What do the marks mean?",
        "the stone");
    addResponse("first conversation", "Who works the mill?",
        "@S@'Adereth runs it, and she knows every sack by its tally.'");
    addResponseTopic("first conversation", "Who works the mill?",
        "the mill");
}
