//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Tobin");
    short("Tobin Shale, shepherd of the south cut");
    description("Tobin follows sheep trails through the hazel stand "
        "and whistles for dogs that no longer answer.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/eledhel/hadrath/characters/tobinConversation.c");
}
