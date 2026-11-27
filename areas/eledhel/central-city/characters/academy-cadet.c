//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

protected void Setup()
{
    Name("Berrec");
    short("Berrec, an Aegis cadet");
    description("Berrec pauses outside the academy to retie a "
        "practice bracer.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("aegis guard", 3);
    addConversation(
        "/areas/eledhel/central-city/characters/"
        "academy-cadetConversation.c");
}
