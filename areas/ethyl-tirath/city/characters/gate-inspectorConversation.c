//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Gevran sets down his slate "
        "and gestures toward the marked inspection line. @S@'Keep the "
        "road clear and we will have you through in good time.'");
    addTopic("inspection", "@S@'Returning parties are checked for "
        "weapons and searched before they pass. The archers are ready, "
        "but no one here wants a quarrel. We keep the rule consistent.'");
    addTopic("the gate", "@S@'There are enough Aegis on the wall for "
        "every lane and tower. We trade posts by the bell, so the watch "
        "does not depend on one tired pair of eyes.'");
    addTopic("city", "@S@'The harbor is east from the market crossing. "
        "The Magistrate's records room is north of the civic square.'");
    addResponse("first conversation", "Why search returning parties?",
        "@D@He taps the inspection slate with a gloved finger.");
    addResponseTopic("first conversation", "Why search returning parties?",
        "inspection");
    addResponse("first conversation", "Are the archers expecting trouble?",
        "@D@Gevran glances up at the quiet wall walk.");
    addResponseTopic("first conversation",
        "Are the archers expecting trouble?", "the gate");
    addResponse("first conversation", "Where can I find the harbor?",
        "@D@He points toward the market avenue.");
    addResponseTopic("first conversation", "Where can I find the harbor?",
        "city");
}
