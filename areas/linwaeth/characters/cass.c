//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Cass Inaeus");
    short("Cass Inaeus, the youngest child of the Looming Stag");
    description("Cass keeps her brother's letters close and asks "
        "travelers what the Aegis is like in the capital.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation("/areas/linwaeth/characters/cassConversation.c");
}
