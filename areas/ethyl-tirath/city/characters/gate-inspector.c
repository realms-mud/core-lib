//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Gevran");
    short("Gevran, an Aegis gate inspector");
    description("Gevran checks packs with brisk care and leaves enough "
        "room for travelers to stand clear of the cart lane.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("city guard", 8);
    addConversation(
        "/areas/ethyl-tirath/city/characters/gate-inspectorConversation.c");
}
