//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Gethen lays a finished shoe "
        "on the bench to cool. @S@'If it is a horse or wagon that "
        "brought you here, I can look at the fittings.'");
    addTopic("farriery", "@S@'Most of my work is shoes, pins, and "
        "harness buckles. The Aegis brings its own tack, but I keep "
        "the local cart teams moving too.'");
    addTopic("repair", "@S@'A cracked strap can be replaced before "
        "it fails. Bring me the whole harness and I will show you "
        "what is worn through.'");
    addTopic("city", "@S@'The road south leaves through the gate. "
        "For the harbor, take the avenue to the market crossing "
        "and turn east.'");
    addResponse("first conversation", "What do you make here?",
        "@D@He gestures toward the hanging tack.");
    addResponseTopic("first conversation", "What do you make here?",
        "farriery");
    addResponse("first conversation", "Can you repair a harness?",
        "@D@Gethen wipes his hands on a leather apron.");
    addResponseTopic("first conversation", "Can you repair a harness?",
        "repair");
    addResponse("first conversation", "How do I reach the harbor?",
        "@D@He points through the open shop front.");
    addResponseTopic("first conversation", "How do I reach the harbor?",
        "city");
}
