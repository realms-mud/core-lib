//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Miri");
    short("Miri, Dorran's granddaughter");
    description("Miri keeps a careful tally of skipping stones on a "
        "driftwood post. She has a torn picture from Iver's library "
        "book and is certain it proves the river rock has an elephant's "
        "trunk.");

    Gender("female");
    Race("human");
    addConversation("/areas/evenholt/river-celebuin/characters/"
        "conversations/miri.c");
}
