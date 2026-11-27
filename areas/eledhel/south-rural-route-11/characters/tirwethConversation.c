//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'The pasture is shared, but each "
        "farm keeps its own count. I would not blame a neighbor for a "
        "lost fleece before checking the tally and the watercourse.'");
}
