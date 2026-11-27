//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Mairen");
    short("Mairen, a civic records clerk");
    description("Mairen keeps a finger between the pages of a harbor "
        "ledger while she answers questions.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("farmer", 3);
    addConversation(
        "/areas/ethyl-tirath/city/characters/civic-clerkConversation.c");
}
