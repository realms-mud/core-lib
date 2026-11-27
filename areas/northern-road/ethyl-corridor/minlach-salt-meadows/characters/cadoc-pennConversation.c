//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'The sea is never late. People "
        "are late, and then blame the tide.'");
    addTopic("tide bell", "@D@Cadoc checks the bell rope. @S@'Half "
        "flood is the warning. Do not take a cart across the dike "
        "after the second ring.'");
    addTopic("old table", "@S@'My wife's table still marks the safe "
        "ebb. I can read it, but the ink is going.'");
    addResponse("first conversation", "When should the bell be rung?",
        "@D@You ask how the tide warning works.");
    addResponseTopic("first conversation", "When should the bell be rung?",
        "tide bell");
    addResponse("first conversation", "Can I see your tide table?",
        "@D@You ask about the folded sheet.");
    addResponseTopic("first conversation", "Can I see your tide table?",
        "old table");
}
