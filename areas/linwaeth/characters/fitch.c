//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Fitch");
    short("Fitch, a quick-footed boy of the outcast camp");
    description("Fitch knows the low paths between the camp, the town "
        "wall, and the roofs. He watches who carries food as closely as "
        "who carries a purse.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("rogue", 2);
    addConversation("/areas/linwaeth/characters/fitchConversation.c");
}
