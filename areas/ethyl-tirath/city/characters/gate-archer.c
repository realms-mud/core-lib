//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Dessa");
    short("Dessa, an Aegis wall archer");
    description("Dessa watches the road from a sheltered arrow slit, "
        "her bow ready but lowered.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("city guard", 7);
    addConversation(
        "/areas/ethyl-tirath/city/characters/gate-archerConversation.c");
}
