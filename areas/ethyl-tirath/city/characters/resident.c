//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Talia");
    short("Talia, a resident of the upper ward");
    description("Talia folds a small shirt beside the kitchen table "
        "and pauses to greet a visitor.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/ethyl-tirath/city/characters/residentConversation.c");
}
