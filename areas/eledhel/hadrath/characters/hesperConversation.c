//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Hesper turns a hard ring loaf "
        "in her hands. @S@'It fits over a saddle horn, and it lasts longer "
        "than a promise from the keep.'");
    addTopic("her brother", "@S@'Madoc used to borrow coppers from me. "
        "Now he buys cider for the barracks. I do not like the arithmetic.'");
    addResponse("first conversation", "Do you trust the watch?",
        "@S@'I trust the riders. It is the books I want to understand.'");
    addResponseTopic("first conversation", "Do you trust the watch?",
        "her brother");
}
