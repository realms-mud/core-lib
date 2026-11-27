//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Ulla");
    short("Ulla Fenwick, keeper of the Stag's Well tenure board");
    description("Ulla keeps the rider's tenure board level and "
        "refuses to let custom decide which of her children serves.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/ullaConversation.c");
}
