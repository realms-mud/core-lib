//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Maren checks the press door "
        "before answering. @S@'The orchard has its turn, but the "
        "lower crofts have a claim too. Water has not run through "
        "our outlet since the last pressing.'");
    addTopic("press ledger", "@S@'The ledger is in the cellar below "
        "the press. It records the last shut-off and the repair crew "
        "that checked the gate.'");
    addResponse("first conversation", "Did the orchard take the water?",
        "@D@You ask about the lower fields.");
    addResponseTopic("first conversation", "Did the orchard take the water?",
        "press ledger");
    addResponse("first conversation", "Can I inspect the press cellar?",
        "@D@Maren points to the hatch beside the press.");
}
