//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Dace Ambry");
    short("Corporal Dace Ambry");
    description("Corporal Ambry watches the south-gate road for a recruit "
        "who slipped away from the picket.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("aegis guard", 4);
    addConversation(
        "/areas/eledhel/southern-rural/characters/dace-ambryConversation.c");
}
