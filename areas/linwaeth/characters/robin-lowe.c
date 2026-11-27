//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Robin Lowe");
    short("Robin Lowe, teamster at Kell's cart yard");
    description("Robin's silver wages have bought his mother a new "
        "roof, but he avoids saying what the loads contain.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation("/areas/linwaeth/characters/robin-loweConversation.c");
}
