//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'Linwaeth arose under nobody's "
        "decree. It arose under carpenters.'");
    addTopic("founding records", "@S@'The poem in Bryleth Ascendant "
        "says the town arose under her decree. Chronicle II gives "
        "the year: 326. A classroom should show both.'");
    addTopic("kingdom book", "@S@'The Founding of Eledhel concerns "
        "the kingdom, not Linwaeth's own founding. Read the title "
        "before you argue with a book.'");
    addTopic("letters by post", "@S@'Elspeth Rush is learning her "
        "letters by post. She sends back fewer mistakes every month.'");
    addResponse("first conversation", "What do the records say?",
        "@S@'The poem and the chronicle disagree about the banner. "
        "They do not disagree about the town's birthday.'");
    addResponseTopic("first conversation", "What do the records say?",
        "founding records");
    addResponse("founding records", "What about the book on the shelf?",
        "@S@'That book tells how Eledhel was founded. This is a "
        "different question.'");
    addResponseTopic("founding records",
        "What about the book on the shelf?", "kingdom book");
    addResponse("first conversation", "Do you teach by post?",
        "@S@'When the road is too long for a lesson, a letter will do.'");
    addResponseTopic("first conversation", "Do you teach by post?",
        "letters by post");
}
