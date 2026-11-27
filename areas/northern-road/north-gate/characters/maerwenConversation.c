//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Maerwen brushes soil from a "
        "bundle of leeks. @S@'A leek is patient. A cart-driver is not. "
        "The boy would rather follow the lamps than mind his rows.'");
    addTopic("market gardens", "@S@'The city wants clean greens before "
        "sunrise. We use the Alder Cut, settle the rota, and load by "
        "lantern. If one fails, everyone hears about it.'");
    addTopic("water", "@S@'The Low Cut belongs to Erator's tenants, "
        "but the upper plots need its overflow returned on time. "
        "Clemence keeps the book. Ask her before choosing a side.'");
    addResponse("first conversation", "How do the gardens supply the city?",
        "@D@You ask Maerwen about the early carts.");
    addResponseTopic("first conversation",
        "How do the gardens supply the city?", "market gardens");
    addResponse("first conversation", "What is happening with the water?",
        "@D@You ask whether the cuts are still running.");
    addResponseTopic("first conversation",
        "What is happening with the water?", "water");
}
