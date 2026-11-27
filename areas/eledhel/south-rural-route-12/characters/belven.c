//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Belven");
    short("Belven, a forester of Aelwen");
    description("Belven checks the boundary stones and keeps the woodland "
        "verges clear of fallen limbs.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("forester", 4);
    addConversation(
        "/areas/eledhel/south-rural-route-12/characters/"
        "belvenConversation.c");
}
