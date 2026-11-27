//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Ysolt compares a cloth sample "
        "with the marks on a slate. @S@'The shade must be repeatable.'");
    addTopic("dye batches", "@S@'Ossen can tell you which order a bolt "
        "belongs to. I keep the vat notes so the next batch will match.'");
    addResponse("first conversation", "How do you match a color?",
        "@D@Ysolt points to the batch marks.");
    addResponseTopic("first conversation", "How do you match a color?",
        "dye batches");
}
