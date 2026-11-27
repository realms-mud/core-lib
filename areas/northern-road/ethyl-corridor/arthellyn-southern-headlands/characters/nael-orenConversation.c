//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Nael wipes his hands on a clean "
        "cloth and nods toward the nets. @S@'The bay has been generous "
        "this week. Keep clear of the outer reef unless Maira has marked "
        "the crossing.'");
    addTopic("the catch", "@S@'The small silver fish go back for bait. "
        "The rest are split between the smokehouse and the boats. A good "
        "catch is shared before anyone counts a price.'");
    addTopic("the landing", "@S@'The stone ramp is older than I am. "
        "Dorin keeps it clear when he is not working on a hull. The "
        "mooring posts are sound, but check a line after a gale.'");
    addTopic("the road", "@S@'The road is easy to follow north. Sella "
        "keeps a ledger of weather and beds, and Maira will tell you "
        "when the high path is safer than the shore.'");
    addResponse("first conversation", "When will the boats return?",
        "@D@Nael looks toward the bay. @S@'After the next slack water. "
        "If the warning lantern opens, they will wait outside the reef.'");
    addResponseTopic("first conversation", "When will the boats return?",
        "the landing");
    addResponse("first conversation", "Can I buy fish?",
        "@D@He gestures toward the crates. @S@'Ask Sella about the "
        "smoked share. I keep only what the families need for supper.'");
    addResponseTopic("first conversation", "Can I buy fish?",
        "the catch");
}
