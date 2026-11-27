//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Aglaradan watches your hands "
        "before he looks at your face. @S@'If you have come to ask for "
        "a crown, you have mistaken the house.'");
    addTopic("the arrows", "@S@'I leave marks where a careful eye will "
        "find them. They are directions, not an invitation to trample "
        "every nest between here and the city.'");
    addTopic("archery", "@D@He turns the bow so its worn grip faces "
        "you. @S@'A bow rewards patience. If you want a lesson, bring "
        "your own arrows and listen before you loose.'");
    addTopic("Iver's coffee", "@S@'Iver brings coffee twice each "
        "season. He knows better than to ask for mine before breakfast.'");
    addResponse("first conversation", "Why are there arrows in the trees?",
        "@D@You ask about a small cut in a marker trunk.");
    addResponseTopic("first conversation",
        "Why are there arrows in the trees?", "the arrows");
    addResponse("first conversation", "Can you teach me archery?",
        "@D@You ask about the bow at his side.");
    addResponseTopic("first conversation", "Can you teach me archery?",
        "archery");
    addResponse("first conversation", "Who brings you coffee?",
        "@D@You mention the peddler with the mule.");
    addResponseTopic("first conversation", "Who brings you coffee?",
        "Iver's coffee");
}
