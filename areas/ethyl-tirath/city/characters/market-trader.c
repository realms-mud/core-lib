//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Orven");
    short("Orven, a market trader");
    description("Orven keeps a measuring rod across his stall and "
        "calls out the day's fair weights.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("merchant", 5);
    addConversation(
        "/areas/ethyl-tirath/city/characters/market-traderConversation.c");
}
