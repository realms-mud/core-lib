//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Goodwife Ama Stell");
    short("Goodwife Ama Stell, steward of the Werric chapter");
    description("Ama counts the stores, minds the household, and knows "
        "which young knight has eaten twice.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("innkeeper", 4);
    addConversation(
        "/areas/linwaeth/characters/goodwife-ama-stellConversation.c");
}
