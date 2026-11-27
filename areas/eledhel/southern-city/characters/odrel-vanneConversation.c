//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Odrel turns the gate ledger "
        "toward you. @S@'Name, trade, and what's in the cart. Lie to me "
        "about the cart if you must. The name I keep.'");
    addTopic("gate chits", "@S@'Take these service chits around the "
        "district. Halwen can check a wheel mark, Faler can record a "
        "berth, and Averin can enter a petition receipt. Bring the "
        "stamped receipt to Carn afterward.'");
    addTopicEvent("gate chits", "beginGateIntroduction");
    addResponse("first conversation", "I am new to Southgate.",
        "@D@Odrel opens a clean line in the ledger.");
    addResponseTopic("first conversation", "I am new to Southgate.",
        "gate chits");
    addTopic("gate levy", "@S@'Carn owes the levy on his cart. He is "
        "not the only one behind, but he is the one trying to carry "
        "it alone.'");
    addResponse("first conversation", "What is the gate levy?",
        "@D@Odrel taps a line in the old ledger.");
    addResponseTopic("first conversation", "What is the gate levy?",
        "gate levy");
    addTopic("gate rumors", "@S@'I pass a useful word to folk who keep "
        "their word in my ledger.'");
    addTopicEvent("gate rumors", "shareGateRumor");
    addResponse("first conversation", "Have you heard anything useful?",
        "@D@Odrel glances toward the gate and lowers his voice.");
    addResponseTopic("first conversation",
        "Have you heard anything useful?", "gate rumors");
}
