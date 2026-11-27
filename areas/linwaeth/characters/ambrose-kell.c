//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Ambrose Kell");
    short("Ambrose Kell, master of the Linwaeth cart yard");
    description("Ambrose remembers the name of every carter and the "
        "shape of every road bill, and is generous with both time and coin.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("grocer", 5);
    addConversation("/areas/linwaeth/characters/ambrose-kellConversation.c");
}
