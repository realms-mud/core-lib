//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Garrow watches the wheel turn. "
        "@S@'Promises do not turn a millstone. The keep owes for three "
        "sacks already.'");
    addTopic("the flour", "@S@'Hesper bakes the riders' bread. I grind "
        "the barley. We both do our work, whether the silver comes or not.'");
    addResponse("first conversation", "Who depends on the mill?",
        "@S@'Every house from the well to the paddocks, and the watch.'");
    addResponseTopic("first conversation", "Who depends on the mill?",
        "the flour");
}
