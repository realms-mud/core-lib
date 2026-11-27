//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'A fleece bundle is missing its "
        "destination mark, not its wool. The split tags are easy to lose "
        "in the drain. Bring one back and I can check the duplicate tally "
        "before anyone calls it theft.'");
}
