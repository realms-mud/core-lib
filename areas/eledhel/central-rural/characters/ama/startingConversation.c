//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/eledhel/central-rural/characters/"
    "quest-conversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Ama checks the loaves cooling "
        "beside the oven. @S@'The gate watch eats before the morning "
        "rush, if the road and the carts both behave.'");
    addTopic("gate bread", "@S@'I have four loaves for the west-gate "
        "watch. Rethan's back is troubling him, and I cannot leave "
        "the kitchen before the breakfast crowd arrives.'");
    addTopic("delivery accepted", "@D@Ama wraps four warm loaves in "
        "a clean cloth. @S@'Take them west to the gate. If you meet "
        "Pera on the road, use your judgment; I will explain the delay.'");
    addTopicEvent("delivery accepted", "beginGateBread");

    addResponse("first conversation", "Can I help with the gate delivery?",
        "@D@You ask about the wrapped loaves.");
    addResponseTopic("first conversation",
        "Can I help with the gate delivery?", "gate bread");
    addResponse("gate bread", "I will carry them to the watch.",
        "@D@Ama wraps the loaves for the road.");
    addResponseTopic("gate bread", "I will carry them to the watch.",
        "delivery accepted");
}
