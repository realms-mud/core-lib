//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Thessa draws a finger along "
        "the rope's lay. @S@'Every rope is a promise. Some promises "
        "are shorter than others.'");
    addTopic("the lift rope", "@S@'The lift needs sound rope and sound "
        "pins. Corven checks the cage; I keep the hemp fit for it.'");
    addResponse("first conversation", "What work do you do here?",
        "@D@You ask about the rope bundles stacked by the bench.");
    addResponseTopic("first conversation", "What work do you do here?",
        "the lift rope");
}
