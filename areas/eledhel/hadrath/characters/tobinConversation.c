//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Tobin studies the muddy bank. "
        "@S@'She counts sheep. I count her. We both lose track.'");
    addTopic("the lost dogs", "@S@'Ghost's loose mares have been "
        "running the wood edge. My dogs went after them and did not come "
        "back.'");
    addResponse("first conversation", "Can the mares be brought back?",
        "@S@'Gwion knows horses. I know where they water.'");
    addResponseTopic("first conversation",
        "Can the mares be brought back?", "the lost dogs");
}
