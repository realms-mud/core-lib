//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Ceredh");
    short("Ceredh, a wool tally keeper");
    description("Ceredh records the shared pasture's fleeces before the "
        "loads travel on toward the southern market.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
    addConversation(
        "/areas/eledhel/south-rural-route-11/characters/"
        "ceredhConversation.c");
}
