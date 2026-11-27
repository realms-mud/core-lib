//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Bram checks a cinch twice. "
        "@S@'I can count barley. A horse does not keep still long enough "
        "to count.'");
    addTopic("his fall", "@S@'The mare slipped by the old boundary oak. "
        "I know it was not her fault. Knowing is not the same as climbing "
        "back up.'");
    addResponse("first conversation", "Could Lowri take your turn?",
        "@S@'She already rides better than I did before the fall.'");
    addResponseTopic("first conversation", "Could Lowri take your turn?",
        "his fall");
}
