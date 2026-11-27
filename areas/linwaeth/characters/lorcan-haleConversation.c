//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I don't hate anyone. I have "
        "a budget, and winter does not care what I meant well.'");
    addTopic("camp winter", "@S@'The camp needs shelter. I need to "
        "know how many people, what the shed holds, and whether they "
        "will take the gate work.'");
    addTopic("camp winter accepted", "@D@You agree to learn what the "
        "camp needs before recommending where it should winter.");
    addTopicEvent("camp winter accepted", "beginWinterForCamp");
    addResponse("first conversation", "Can I help with the camp?",
        "@S@'Bring me a count and a clear look at the old shed. "
        "Then I will hear what Brannoc thinks.'");
    addResponseTopic("first conversation", "Can I help with the camp?",
        "camp winter");
    addResponse("camp winter", "I will find out.",
        "@D@You begin the winter arrangements for the outcast camp.");
    addResponseTopic("camp winter", "I will find out.",
        "camp winter accepted");
}
