//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Mairen closes the ledger "
        "carefully. @S@'Petitions go to the public desk downstairs. "
        "Records are copied here, where the pages stay dry.'");
    addTopic("records", "@S@'The Magistrate keeps harbor tallies, "
        "land transfers, and tax rolls in separate books. If a number "
        "does not match, we check the source before changing it.'");
    addTopic("the magistrate", "@S@'The Magistrate hears petitions "
        "on posted days. Most visits are ordinary: a boundary line, "
        "a cargo count, or a request for a certified copy.'");
    addTopic("harbor", "@S@'The harbor clerk records each berth and "
        "unloading order. We reconcile those figures with the city "
        "register before the month closes.'");
    addResponse("first conversation", "What is kept in these books?",
        "@D@She taps the separate shelf labels.");
    addResponseTopic("first conversation",
        "What is kept in these books?", "records");
    addResponse("first conversation", "Can I speak to the Magistrate?",
        "@D@Mairen points toward the public counter.");
    addResponseTopic("first conversation",
        "Can I speak to the Magistrate?", "the magistrate");
    addResponse("records", "How do you check the harbor figures?",
        "@D@She turns to a page ruled into narrow columns.");
    addResponseTopic("records", "How do you check the harbor figures?",
        "harbor");
}
