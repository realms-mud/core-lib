//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Vargath turns from the "
        "account book beside his chair. @S@'The next one to call me "
        "an imbecile will die. State your business.'");
    addTopic("iron", "@S@'My iron is the cheapest in Eledhel. That "
        "is a virtue. If a bar cracks, you bought it from a fool "
        "who could not judge his own stock.'");
    addTopic("the book", "@D@He taps the dwarven volume, whose pages "
        "remain uncut. @S@'A dragon story. I keep it where a buyer "
        "can see I have better things to do than read.'");
    addTopic("deliveries", "@S@'The carts arrive when they arrive. "
        "I pay for quantity, not excuses. If you have come to bargain, "
        "bring a figure.'");
    addResponse("first conversation", "Tell me about your iron.",
        "@D@You ask about the bars stamped with a crowfoot.");
    addResponseTopic("first conversation", "Tell me about your iron.",
        "iron");
    addResponse("first conversation", "What is that book?",
        "@D@You point to the volume beside him.");
    addResponseTopic("first conversation", "What is that book?",
        "the book");
    addResponse("first conversation", "Who buys your iron?",
        "@D@You ask about the wagons.");
    addResponseTopic("first conversation", "Who buys your iron?",
        "deliveries");
}
