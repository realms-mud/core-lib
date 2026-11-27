//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Elena moves a ledger aside to "
        "make room for you. @S@'I have the household accounts nearly "
        "finished. Nearly is not the same as done, before you ask.'");
    addTopic("household accounts", "@S@'The household eats together "
        "when the keep is at peace. I count the stores so the kitchen "
        "can make good use of what the village sends up.'");
    addTopic("letters", "@D@She rests a hand on the folded letters. "
        "@S@'I have been writing to a friend in Arthellyn. It is good "
        "to know there are people beyond the keep who remember us.'");
    addResponse("first conversation", "How are the accounts?",
        "@D@You ask whether the household stores are in order.");
    addResponseTopic("first conversation", "How are the accounts?",
        "household accounts");
    addResponse("first conversation", "Who are the letters for?",
        "@D@You ask about the letters beside her ledger.");
    addResponseTopic("first conversation", "Who are the letters for?",
        "letters");
}
