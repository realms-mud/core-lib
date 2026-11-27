//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Elis looks up from a wooden "
        "practice sword. @S@'Werrics have proper swords. We have "
        "proper horses. I want the swords.'");
    addTopic("the Werrics", "@S@'There is a Werric precinct in "
        "Linwaeth. I have a letter for them, if Captain Thalen says I may go.'");
    addResponse("first conversation", "Who can write back?",
        "@S@'A knight at the Linwaeth precinct. Captain Thalen knows "
        "the road and the name.'");
    addResponseTopic("first conversation", "Who can write back?",
        "the Werrics");
}
