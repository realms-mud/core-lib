//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'The First needs Urdhan grain, "
        "Endur beef and Hador remounts. The quarter-day is close, and "
        "each steward wants a change to the terms.'");
}
