//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Dorran checks a line with "
        "weathered fingers. @S@'The river gives. The river takes. "
        "It never explains itself.'");
    addTopic("the baskets", "@S@'Something has worried the weir baskets "
        "again. Otter, most likely. They have better sense than I do "
        "about when to leave a river alone.'");
    addTopic("Miri", "@S@'My granddaughter keeps the stones and the "
        "arguments. Maudrey at the manor buys my smoked trout when I "
        "have enough to spare.'");

    addResponse("first conversation", "What happened to the baskets?",
        "@D@You ask about the split weave by the water.");
    addResponseTopic("first conversation", "What happened to the baskets?",
        "the baskets");
    addResponse("first conversation", "Who keeps the stone tally?",
        "@D@You look toward the driftwood post.");
    addResponseTopic("first conversation", "Who keeps the stone tally?",
        "Miri");
}
