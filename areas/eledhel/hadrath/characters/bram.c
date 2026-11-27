//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Bram");
    short("Bram Fenwick, a farmhand with a careful eye for horses");
    description("Bram checks the bridles at the well, but keeps "
        "his distance from the saddle that threw him.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/hadrath/characters/bramConversation.c");
}
