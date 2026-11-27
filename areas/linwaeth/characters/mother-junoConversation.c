//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Fever crosses a town wall "
        "without asking whose side a family is on.'");
    addTopic("winter stores", "@S@'We have enough broth for the sick "
        "and dry straw for now. I need a count before I promise more.'");
    addTopic("camp counted", "@D@You agree to help Juno count the "
        "camp's families and winter supplies.");
    addTopicEvent("camp counted", "countCamp");
    addResponse("first conversation", "What does the camp need?",
        "@S@'Blankets, dry ground, and medicine from someone who "
        "does not ask for a town seal.'");
    addResponseTopic("first conversation", "What does the camp need?",
        "winter stores");
    addResponse("winter stores", "I will help with the count.",
        "@D@You help Juno record the households and supplies.");
    addResponseTopic("winter stores", "I will help with the count.",
        "camp counted");
}
