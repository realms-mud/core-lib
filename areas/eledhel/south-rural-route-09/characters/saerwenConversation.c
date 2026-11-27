//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Saerwen sets down her plumb line "
        "beside the boundary stone. @S@'The road marks should agree with "
        "the old field wall.'");
    addTopic("the boundary stone", "@S@'Its footing has shifted toward "
        "the drain. The carved line is sound, but the wet ground has "
        "tilted it. Compare it with the wall before moving anything.'");
    addTopic("the patrol count", "@S@'No patrol is missing. A cart turned "
        "off at the leaning stone and doubled back through the pasture.'");
    addResponse("first conversation", "What is wrong with the stone?",
        "@S@'Check the cut line against the field wall and look at the "
        "soft ground around its base.'");
    addResponseTopic("first conversation", "What is wrong with the stone?",
        "the boundary stone");
}
