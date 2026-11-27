//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'The King's Road is busy when the "
        "wool carts move. A wet tag may wash east from the shared pasture, "
        "but the proper tally will tell whether a load was delayed or sent "
        "to another buyer.'");
}
