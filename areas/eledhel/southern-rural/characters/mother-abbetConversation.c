//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'Three judges and a bishop have "
        "left shirts in my care. I know what each one spills. Now linen "
        "is vanishing from the hedges, and so is my daughter.'");
}
