//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@S@'The gate tally says a cart can "
        "leave lighter than it arrived. Tavren keeps the field book; "
        "check it before you accuse a grower.'");
    addTopic("salt route", "@S@'The false-bottomed crates carry the "
        "Salt Owls' fish-hook mark. Their city contact belongs to the "
        "Southern Drains crew, not the northern Low Road.'");
}
