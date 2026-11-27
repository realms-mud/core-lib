//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Lethren");
    short("Lethren, a Dhorlen crofter");
    description("Lethren keeps the mill cart tally and checks the "
        "flood marks before sending a load across the ford.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/eledhel/south-rural-route-07/characters/"
        "lethren/startingConversation.c");
}
