//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Penrick");
    short("Old Penrick, keeper of the Red Ford iron pits");
    description("Penrick clears red water from the shallow pits and "
        "sets bog iron out to dry.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/hadrath/characters/penrickConversation.c");
}
