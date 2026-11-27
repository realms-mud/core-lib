//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Tinruth checks the distance "
        "between two stone markers. @S@'A lesson is useful only if "
        "everyone knows where the exercise ends.'");
    addTopic("the exercise", "@S@'The ground is a map, not a battlefield. "
        "We mark the safe routes, stop when the signal sounds, and "
        "leave every stream and path as we found it.'");
    addTopic("the cave", "@D@He points to the limestone slope. "
        "@S@'The cave is natural. Do not follow a passage if the water "
        "is rising, and never mistake an exercise marker for a prize.'");
    addResponse("first conversation", "What are the markers for?",
        "@D@You ask about the stones in the clearing.");
    addResponseTopic("first conversation", "What are the markers for?",
        "the exercise");
    addResponse("first conversation", "Is there a way into the cave?",
        "@D@You ask about the rock face.");
    addResponseTopic("first conversation", "Is there a way into the cave?",
        "the cave");
}
