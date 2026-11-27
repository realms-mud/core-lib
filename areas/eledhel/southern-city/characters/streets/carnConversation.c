//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Carn draws his cart to the side "
        "for pedestrians. @S@'There is room to pass now.'");
    addTopic("cart traffic", "@S@'Drivers keep to the marked lane near "
        "the shops. A stopped cart can hold up the whole street.'");
    addResponse("first conversation", "Is cart traffic heavy?",
        "@D@He glances toward the crossing.");
    addResponseTopic("first conversation", "Is cart traffic heavy?",
        "cart traffic");
    addTopic("levy receipt", "@S@'Odrel sent you with a stamped receipt? "
        "I can settle the levy, ask you to vouch for me, or let him know "
        "I cannot pay it.'");
    addTopicEvent("levy receipt", "deliverCarnReceipt");
    addResponse("first conversation", "How is the gate levy going?",
        "@D@Carn checks the cart's empty purse-hook.");
    addResponseTopic("first conversation", "How is the gate levy going?",
        "levy receipt");
    addTopic("pay Carn's levy", "@S@'That is ten coins I can put toward "
        "the levy. I will not forget it.'");
    addTopicEvent("pay Carn's levy", "payCarnLevy");
    addTopic("vouch for Carn", "@S@'If you tell Odrel I have earned "
        "another week, I will have time to make the money.'");
    addTopicEvent("vouch for Carn", "vouchForCarn");
    addTopic("report Carn's levy", "@S@'Then give Odrel the truth. I "
        "will answer the notice when it comes.'");
    addTopicEvent("report Carn's levy", "reportCarnLevy");
    addResponse("levy receipt", "I will pay the ten coins.",
        "@D@Carn accepts the offer without pretending it is a small sum.");
    addResponseTopic("levy receipt", "I will pay the ten coins.",
        "pay Carn's levy");
    addResponse("levy receipt", "I will vouch for you.",
        "@D@Carn nods, aware that the choice is yours to make.");
    addResponseTopic("levy receipt", "I will vouch for you.",
        "vouch for Carn");
    addResponse("levy receipt", "I will report the unpaid levy.",
        "@D@Carn does not argue with an honest account.");
    addResponseTopic("levy receipt", "I will report the unpaid levy.",
        "report Carn's levy");
}
