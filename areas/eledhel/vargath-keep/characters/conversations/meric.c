//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Meric gives you a measured "
        "look. @S@'Quantity is a promise. Quality is a lie you'll "
        "be held to. Which do you want to discuss?'");
    addTopic("quality", "@S@'A sound bar bends before it breaks. "
        "Crowfoot iron can look clean until it cools. Ask a smith "
        "to test it before you trust a shipment.'");
    addTopic("the signet", "@D@He touches the small ring on his hand. "
        "@S@'A keepsake. It reminds me that even a well-mounted "
        "horse can be caught in bad weather.'");
    addTopic("the schedule", "@S@'I review orders and delivery dates. "
        "The mine-lord hates a delay; the buyer hates a surprise. "
        "I try to keep both from becoming expensive.'");
    addResponse("first conversation", "How do you judge the iron?",
        "@D@You ask about the crowfoot-marked bars.");
    addResponseTopic("first conversation", "How do you judge the iron?",
        "quality");
    addResponse("first conversation", "What does your signet mean?",
        "@D@You ask about the horse beneath the clouds.");
    addResponseTopic("first conversation", "What does your signet mean?",
        "the signet");
    addResponse("first conversation", "What do you do here?",
        "@D@You ask why he studies the order books.");
    addResponseTopic("first conversation", "What do you do here?",
        "the schedule");
}
