//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Mabyn looks over the supper "
        "list. @S@'You can't pay a rider in soup. I've tried. They want both.'");
    addTopic("riders' supper", "@S@'Rees has the orchard cider. "
        "If the horses take the windfalls again, we will be eating dry bread.'");
    addResponse("first conversation", "What can I do?",
        "@S@'Ask Rees about the cider, and tell Gwion to keep the "
        "remounts out of his trees.'");
    addResponseTopic("first conversation", "What can I do?",
        "riders' supper");
}
