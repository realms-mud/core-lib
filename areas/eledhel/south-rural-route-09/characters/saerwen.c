//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Saerwen");
    short("Saerwen, keeper of the Hadrath boundary stones");
    description("Saerwen checks the old boundary marks for the Hadrath "
        "patrols. She carries a waxed notebook and a plumb line.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/eledhel/south-rural-route-09/characters/"
        "saerwenConversation.c");
}
