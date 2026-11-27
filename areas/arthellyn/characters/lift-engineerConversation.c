//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Corven checks a pin against the "
        "gauge on his bench. @S@'The cage is sound. Let it settle at a "
        "landing before stepping aboard, and leave the counterweight "
        "rail to me.'");
    addTopic("the lift", "@S@'It runs from this dock shaft to the upper "
        "cliff platform. The middle of the rise is cold with waterfall "
        "mist, even on a clear day.'");
    addTopic("the machinery", "@D@He taps the drawn marks on the "
        "counterweight ledger. @S@'Pins, rope, guides, and brake. "
        "If one mark is out, the cage stays put until I check it.'");
    addResponse("first conversation", "How does the lift work?",
        "@S@'The cage and counterweight share the shaft. The mechanism "
        "does the lifting; you do not need to touch the ropes.'");
    addResponseTopic("first conversation", "How does the lift work?",
        "the lift");
    addResponse("first conversation", "Can you repair the lift?",
        "@D@Corven closes the tool roll. @S@'Routine inspection is my "
        "work. If you have found a fault, point it out and keep clear "
        "of the shaft until I have checked it.'");
    addResponseTopic("first conversation", "Can you repair the lift?",
        "the machinery");
    addResponse("the lift", "Where is the upper landing?",
        "@S@'Follow the cliff walk west from the platform. The keep "
        "forecourt is the first broad turning place.'");
}
