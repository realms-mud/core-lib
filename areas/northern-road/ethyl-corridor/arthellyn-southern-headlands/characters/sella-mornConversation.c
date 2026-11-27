//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Sella moves a cup away from the "
        "ledger and offers you the clear side of the table. @S@'The road "
        "is passable, the stable has room, and the hearth is warm.'");
    addTopic("the waystop", "@S@'It is no town, just a landing, a stable, "
        "and a common room. We share the smokehouse and keep enough dry "
        "food for anyone stranded by a storm.'");
    addTopic("the road", "@S@'The high road north is firm. Ask Maira "
        "before trying the reef, and leave the watch lantern to its "
        "keeper. The tide can change faster than a traveler expects.'");
    addTopic("the people", "@S@'Nael brings the catch, Dorin keeps the "
        "boats sound, and Maira watches the outer water. I keep the "
        "ledger and make sure no one walks on without a meal.'");
    addResponse("first conversation", "Do you have a bed?",
        "@D@She opens the ledger to a clean page. @S@'There is a dry "
        "room tonight. Leave your name and tell me if you need the stable.'");
    addResponseTopic("first conversation", "Do you have a bed?",
        "the waystop");
    addResponse("first conversation", "Who can tell me about the coast?",
        "@D@Sella points toward the watch path. @S@'Maira knows the "
        "outer water. Nael knows the landing, and Dorin knows every "
        "plank that has crossed it.'");
    addResponseTopic("first conversation",
        "Who can tell me about the coast?", "the people");
}
