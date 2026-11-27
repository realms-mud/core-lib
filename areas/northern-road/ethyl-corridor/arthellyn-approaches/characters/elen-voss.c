//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Elen Voss");
    short("Elen Voss, the gate-road guide");
    description("Elen is an experienced road guide who keeps the "
        "southern approach legible and safe. She checks boundary "
        "markers, carries a lantern at dusk and never sends visitors "
        "through private orchard lanes.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("archer", 4);
    addConversation(
        "/areas/northern-road/ethyl-corridor/arthellyn-approaches/characters/"
        "elen-vossConversation.c");
}
