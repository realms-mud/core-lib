//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Old Pell");
    short("Old Pell, ditch-side withy cutter");
    description("Old Pell cuts willow withies for baskets and knows "
        "where the old drainage cuts run.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/southern-rural/characters/old-pellConversation.c");
}
