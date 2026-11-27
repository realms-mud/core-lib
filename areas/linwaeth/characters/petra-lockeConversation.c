//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'I write what he says. I also "
        "write what happened.'");
    addTopic("cart manifests", "@S@'The day book is for ordinary loads. "
        "If a crate changes hands, its name and hour belong on the page.'");
    addTopic("yard inquiry", "@D@You ask Petra to explain the unexplained "
        "night marks without accusing the carters.");
    addTopicEvent("yard inquiry", "beginKellYard");
    addTopic("local record reviewed", "@D@You compare the tally board "
        "with the ordinary routes and record what it does not show.");
    addTopicEvent("local record reviewed", "confirmLocalEvidence");
    addTopic("inspect the tally", "@D@You are asked to inspect the "
        "public board before drawing a conclusion.");
    addTopic("evidence needed", "@S@'My other book is not proof by "
        "itself. I will not risk the people here until we can compare "
        "the coast, Rhuendhen, and Region E.'");
    addResponse("first conversation", "Do you keep the accounts?",
        "@S@'I keep the yard's books. Mr. Kell signs the totals.'");
    addResponseTopic("first conversation", "Do you keep the accounts?",
        "cart manifests");
    addResponse("first conversation", "Can I help with the night marks?",
        "@D@You ask Petra to show you what the yard's public records say.");
    addResponseTopic("first conversation",
        "Can I help with the night marks?", "yard inquiry");
    addResponse("yard inquiry", "What may I examine?",
        "@S@'The public tally is yours to inspect. My other book is "
        "not.'");
    addResponseTopic("yard inquiry", "What may I examine?",
        "cart manifests");
    addResponse("cart manifests", "What do the night marks tell us?",
        "@S@'Only that something moved. Look at the board, then tell "
        "me what is missing.'");
    addResponseTopic("cart manifests", "What do the night marks tell us?",
        "inspect the tally");
    addResponse("inspect the tally", "I have checked the board.",
        "@D@You report that it gives dates, but no destinations or "
        "cargo descriptions.");
    addResponseTopic("inspect the tally", "I have checked the board.",
        "local record reviewed");
    addResponse("local record reviewed", "What else do you have?",
        "@S@'A second ledger. I will share it when the other roads "
        "give us something to compare.'");
    addResponseTopic("local record reviewed", "What else do you have?",
        "evidence needed");
}
