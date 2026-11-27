//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'The pie is salt lamb, the "
        "samphire is free, and the drip is on the house.'");
    addTopic("halidhen", "@D@Mab slides a wooden cup away from the "
        "leaking roof. @S@'If you need a bed, ask before the carts "
        "come in. They all think a dry corner is a right.'");
    addResponse("first conversation", "Who stays at the Salt House?",
        "@D@You ask about the alehouse.");
    addResponseTopic("first conversation", "Who stays at the Salt House?",
        "halidhen");
}
