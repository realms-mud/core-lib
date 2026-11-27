//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Lydia lifts the pot lid and "
        "lets the steam roll toward you. @S@'A bowl first. The tale "
        "can wait until you have both hands warm.'");
    addTopic("the kitchen", "@S@'The iron pot belonged to the house "
        "before Aglaradan retired here. It has fed hunters, wet "
        "couriers, and people who did not know they were welcome.'");
    addTopic("the household", "@S@'Cyril counts what we have. I make "
        "it stretch. Aglaradan pretends he does not like company, "
        "then asks whether the guest had enough bread.'");
    addResponse("first conversation", "What is in the pot?",
        "@D@You smell coffee, onion, and a little smoke.");
    addResponseTopic("first conversation", "What is in the pot?",
        "the kitchen");
    addResponse("first conversation", "Does Aglaradan have visitors?",
        "@D@You ask about the quiet household.");
    addResponseTopic("first conversation", "Does Aglaradan have visitors?",
        "the household");
}
