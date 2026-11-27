//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Orven measures a length of "
        "cord and marks it with chalk. @S@'The city measure is on the "
        "board. Buyers and sellers can both check me.'");
    addTopic("market", "@S@'This crossing serves the city, not just "
        "the ships. The dock stalls handle bulk goods; here people buy "
        "what they need for the day.'");
    addTopic("measures", "@S@'A standard length saves arguments. "
        "I keep the rod where anyone can see the marks and ask the "
        "Magistrate to settle disputes.'");
    addTopic("directions", "@S@'The harbor is east, the Magistrate's "
        "records are north, and the gate is south. The upper lanes "
        "are quieter if you want to avoid carts.'");
    addResponse("first conversation", "What is sold here?",
        "@D@He points to the everyday goods on the counter.");
    addResponseTopic("first conversation", "What is sold here?",
        "market");
    addResponse("first conversation", "Why display that measuring rod?",
        "@D@Orven places it across the stall.");
    addResponseTopic("first conversation",
        "Why display that measuring rod?", "measures");
    addResponse("first conversation", "Where is the Magistrate's hall?",
        "@D@He gestures north along the avenue.");
    addResponseTopic("first conversation",
        "Where is the Magistrate's hall?", "directions");
}
