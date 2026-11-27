//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Hesk Abernay");
    short("Hesk Abernay, gate tally clerk");
    description("Hesk checks the produce tallies against the carts "
        "coming in from the fields.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("grocer", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/hesk-abernayConversation.c");
}
