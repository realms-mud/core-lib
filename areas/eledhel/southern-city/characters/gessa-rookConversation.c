//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Gessa sets a basket of roots "
        "beside the counter. @S@'Welcome. Take a look before the "
        "harbor bell calls your ship.'");
    addTopic("family provisions", "@S@'My family has sold food on this "
        "quay for three generations. Fresh goods go first; dried stores "
        "are for the longer passage.'");
    addTopic("fair measure", "@S@'A short measure costs a customer once "
        "and a shopkeeper every day after. I weigh everything in sight.'");

    addResponse("first conversation", "What do you keep for a voyage?",
        "@D@Gessa points to the dry shelves and the baskets.");
    addResponseTopic("first conversation",
        "What do you keep for a voyage?", "family provisions");
    addResponse("family provisions", "How do I know the measure is fair?",
        "@S@'The scales sit in the open. Watch as long as you like.'");
    addResponseTopic("family provisions",
        "How do I know the measure is fair?", "fair measure");
}
