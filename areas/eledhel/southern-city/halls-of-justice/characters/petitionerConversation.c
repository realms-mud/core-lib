//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Tobin checks the folded "
        "statement in his hands. @S@'I have been waiting since "
        "morning, but at least someone will hear me.'");
    addTopic("the petition", "@S@'A trader says my cart damaged "
        "his crates. I brought two witnesses and the wheel that "
        "broke. I only want the facts considered.'");

    addResponse("first conversation", "What brings you here?",
        "@S@'A dispute over a cart and some damaged cargo. "
        "I have written down what happened.'");
    addResponseTopic("first conversation", "What brings you here?",
        "the petition");
    addTopic("case accepted", "@S@'Thank you. Start with the broken "
        "wheel, then ask Halwen to verify the maker's mark. Bring "
        "both facts to Lord Justice Melach.'");
    addTopicEvent("case accepted", "beginBrokenWheel");
    addResponse("the petition", "I will look into the wheel.",
        "@D@You agree to establish the facts before proposing a remedy.");
    addResponseTopic("the petition", "I will look into the wheel.",
        "case accepted");
    addTopic("wheel inspected", "@S@'You checked the damage. Halwen "
        "can confirm whether the mark belongs to his workshop.'");
    addTopicEvent("wheel inspected", "inspectBrokenWheel");
    addResponse("the petition", "I inspected the broken wheel.",
        "@D@You describe the broken spoke and the undamaged hub.");
    addResponseTopic("the petition", "I inspected the broken wheel.",
        "wheel inspected");
}
