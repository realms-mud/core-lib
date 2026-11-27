//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Nimeth");
    short("Nimeth, a fish seller");
    description("Nimeth sorts the morning catch into shallow baskets "
        "lined with clean reeds.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("merchant", 4);
    addConversation(
        "/areas/ethyl-tirath/city/characters/fish-sellerConversation.c");
}
