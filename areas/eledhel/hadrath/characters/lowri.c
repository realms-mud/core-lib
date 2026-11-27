//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Lowri");
    short("Lowri Fenwick, a farm girl learning the patrol roads");
    description("Lowri studies hoofprints outside the village and "
        "practices mounting from either side.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/hadrath/characters/lowriConversation.c");
}
