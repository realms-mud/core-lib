//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Oren");
    short("Oren, a wool tally keeper");
    description("Oren keeps the Linwaeth-side fleece count and "
        "rechecks each chalk mark before a cart leaves the commons. "
        "His sister Mireth minds the neighboring sheep fold.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 5);
    addConversation(
        "/areas/eledhel/south-rural-route-17/characters/orenConversation.c");
}
