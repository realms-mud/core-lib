//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Melleth");
    short("Melleth, a household steward");
    description("Melleth keeps the main hall in order without making "
        "the austere stonework feel formal. She sets a fresh candle "
        "beside the guest book and returns each map to its marked place.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("grocer", 4);
    addConversation(
        "/areas/arthellyn/characters/house-stewardConversation.c");
}
