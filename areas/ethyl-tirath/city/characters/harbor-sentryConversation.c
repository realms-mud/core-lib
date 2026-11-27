//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Edrin checks the slate and "
        "steps aside from the wicket. @S@'The camp lane is open to "
        "visitors. Keep clear of the cart route and let me see what "
        "you are carrying.'");
    addTopic("harbor gate", "@S@'This side gate is for the Aegis "
        "receiving traffic. The same inspection rules apply here as "
        "at the south gate; the wall watch needs to know what enters.'");
    addTopic("camp", "@S@'The camp is just beyond the wall. Their "
        "quartermaster takes stores through the wicket, and the docks "
        "are a short walk from the command green.'");
    addResponse("first conversation", "Can I pass through to the camp?",
        "@D@Edrin points to the clear space beside the wicket.");
    addResponseTopic("first conversation",
        "Can I pass through to the camp?", "camp");
    addResponse("first conversation", "What is this gate used for?",
        "@D@He taps the receiving slate.");
    addResponseTopic("first conversation", "What is this gate used for?",
        "harbor gate");
}
