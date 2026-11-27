//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Maudrey lifts the lid from "
        "the iron pot. @S@'There is enough for one more. Sit down "
        "before Aglaradan forgets to eat again.'");
    addTopic("the iron pot", "@S@'The bail handle is wearing thin. "
        "It needs sound iron, not the cheap crowfoot bars that have "
        "started turning up at the farm smithies.'");
    addTopic("coffee", "@S@'Aglaradan is nearly out. Iver is late, "
        "and the old man would rather drink boiled bark than admit "
        "he misses his morning cup.'");
    addTopic("Cyril", "@S@'Cyril is my brother. He signs what he "
        "means, and I translate what he did not say. He has never "
        "once thanked me for improving his message.'");
    addResponse("first conversation", "What needs mending?",
        "@D@You glance at the old pot.");
    addResponseTopic("first conversation", "What needs mending?",
        "the iron pot");
    addResponse("first conversation", "Why is Aglaradan brooding?",
        "@D@You ask why the coffee pot is empty.");
    addResponseTopic("first conversation", "Why is Aglaradan brooding?",
        "coffee");
    addResponse("first conversation", "How do you know Cyril?",
        "@D@You ask about the steward.");
    addResponseTopic("first conversation", "How do you know Cyril?",
        "Cyril");
}
