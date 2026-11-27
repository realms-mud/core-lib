//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Gwion tests a rail with "
        "his weight. @S@'A horse that throws you is giving you an opinion.'");
    addTopic("ghost", "@S@'Ghost is out with the mares again. He "
        "knows the orchard better than the stable.'");
    addResponse("first conversation", "Can the stallion be caught?",
        "@S@'Lowri Fenwick thinks she can gentle him. She is braver "
        "than I am sensible.'");
    addResponseTopic("first conversation", "Can the stallion be caught?",
        "ghost");
}
