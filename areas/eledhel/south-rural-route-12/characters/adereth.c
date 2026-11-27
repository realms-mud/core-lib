//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Adereth");
    short("Adereth, miller of Aelwen");
    description("Adereth keeps the mill's measures and watches the race "
        "where it passes beneath the King's Road.");
    Gender("female");
    Race("human");
    SetUpPersonaOfLevel("miller", 4);
    addConversation(
        "/areas/eledhel/south-rural-route-12/characters/"
        "aderethConversation.c");
}
