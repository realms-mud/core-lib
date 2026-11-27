//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Mabyn Rowe");
    short("Mabyn Rowe, cook for Hadrath Watch");
    description("Mabyn plans the Riders' Supper around the stores "
        "that have not arrived and the food the tenants can spare.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/mabynConversation.c");
}
